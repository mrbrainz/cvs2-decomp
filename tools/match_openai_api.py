#!/usr/bin/env python3
"""R60 opt-in Responses adapter. Standard-library HTTPS, no retries or tool execution.

Only OPENAI_API_KEY supplies credentials. API billing is separate from CLI plan
usage. Dollar enforcement uses frozen verified tariffs, not an invoice guarantee.
"""
from datetime import date
from decimal import Decimal, InvalidOperation
import json
import os
import threading
import urllib.error
import urllib.request

from match_daemon import OpenAICapBlocked

# Official standard short-context rates verified 2026-10-29. No automatic fallback.
SOL_PRICES = dict(model='gpt-6.1-sol', reviewed='2026-10-29',
                  source='https://developers.openai.com/api/docs/models/gpt-6.1-sol',
                  input='2', cached='0.10', write_30m='2.50', output='10')


class ApiFailure(RuntimeError):
    """Sanitized transport/protocol failure; no provider body, URL parameters or credentials."""


def integer(value):
    return type(value) is int and value >= 0


def money(value):
    try:
        number = Decimal(str(value))
    except (InvalidOperation, ValueError):
        raise ValueError('invalid dollar value') from None
    if not number.is_finite() or number < 0:
        raise ValueError('dollar value must be finite and nonnegative')
    return number


class NoRedirect(urllib.request.HTTPRedirectHandler):
    def redirect_request(self, *args, **kwargs):
        return None


def https_transport(secret):
    """No alternate host, proxy, redirects, retries or raw error logging."""
    opener = urllib.request.build_opener(urllib.request.ProxyHandler({}), NoRedirect())
    def post(route, payload):
        if route not in ('/responses', '/responses/input_tokens'):
            raise ApiFailure('unsupported API route')
        request = urllib.request.Request('https://api.openai.com/v1' + route,
            data=json.dumps(payload).encode(), method='POST',
            headers={'Authorization':'Bearer ' + secret, 'Content-Type':'application/json'})
        try:
            with opener.open(request, timeout=180) as response:
                raw = response.read(4 * 1024 * 1024 + 1)
                if len(raw) > 4 * 1024 * 1024:
                    raise ApiFailure('API response exceeds evidence limit')
                # Successful response evidence is scrubbed before leaving transport.
                return json.loads(raw.decode().replace(secret, '[REDACTED]'))
        except urllib.error.HTTPError as error:
            raise ApiFailure('OpenAI HTTP error ' + str(error.code) + '; no retry') from None
        except Exception:
            raise ApiFailure('OpenAI transport or JSON failure; no retry') from None
    return post


class ApiBackend:
    """Compatible with daemon backend(prompt, system), opt-in factory only.

    Count exact formatted input, reserve worst-case 30m writes + capped output,
    settle on complete valid usage. Hold full reservation and halt on unknown
    billing. Serialization covers the count/reserve/create/settle transaction.
    """
    reports_cost_usd = True

    def __init__(self, model, max_usd, max_calls, *, max_input_tokens=10000,
                 max_output_tokens=4096, prices=None, transport=None, observer=None):
        self.prices = dict(prices or SOL_PRICES)
        if model != self.prices.get('model') or model != 'gpt-6.1-sol':
            raise ValueError('explicit model requires a verified matching price card')
        reviewed = date.fromisoformat(self.prices['reviewed'])
        if not 0 <= (date.today() - reviewed).days <= 7:
            raise ValueError('price card requires fresh official verification')
        self.rates = {k:money(self.prices[k]) for k in ('input','cached','write_30m','output')}
        if any(v == 0 for v in self.rates.values()):
            raise ValueError('positive verified prices required')
        if not integer(max_calls) or not integer(max_input_tokens) or not integer(max_output_tokens):
            raise ValueError('nonnegative integer limits required')
        if not 1 <= max_input_tokens <= 10000 or not 16 <= max_output_tokens <= 4096:
            raise ValueError('pilot input/output limits out of range')
        self.model, self.limit, self.max_calls = model, money(max_usd), max_calls
        self.max_input, self.max_output = max_input_tokens, max_output_tokens
        self.spent, self.held, self.calls, self.counts = Decimal(0), Decimal(0), 0, 0
        self.halted = False
        self.lock, self.observer = threading.Lock(), observer
        if transport is None:
            secret = os.environ.get('OPENAI_API_KEY')
            if not secret:
                raise ValueError('OPENAI_API_KEY is not configured')
            self.transport = https_transport(secret)
        else:
            self.transport = transport  # Explicit test seam; no environment credential read.

    def state(self):
        return dict(calls=self.calls, input_count_calls=self.counts, max_calls=self.max_calls, spent_usd=str(self.spent),
                    held_usd=str(self.held), max_usd=str(self.limit), halted=self.halted)

    def emit(self, event, value):
        if self.observer:
            self.observer(event, value)

    def cost(self, usage):
        inputs, outputs = usage.get('input_tokens'), usage.get('output_tokens')
        details = usage.get('input_tokens_details') or {}
        cached, writes = details.get('cached_tokens'), details.get('cache_write_tokens')
        if not all(integer(v) for v in (inputs, outputs, cached, writes)) or cached + writes > inputs:
            raise ApiFailure('incomplete or invalid billing usage')
        write_details = details.get('cache_write_tokens_details')
        if write_details is not None and (not isinstance(write_details, dict) or
                not integer(write_details.get('ttl_12h_tokens')) or
                not integer(write_details.get('ttl_30m_tokens')) or
                write_details['ttl_12h_tokens'] != 0 or write_details['ttl_30m_tokens'] != writes):
            raise ApiFailure('unexpected cache-write lifetime')
        return ((inputs-cached-writes)*self.rates['input'] + cached*self.rates['cached'] +
                writes*self.rates['write_30m'] + outputs*self.rates['output']) / Decimal(1000000)

    def __call__(self, prompt, system):
        with self.lock:
            if self.halted or self.calls >= self.max_calls or self.counts >= self.max_calls or self.spent + self.held >= self.limit:
                raise OpenAICapBlocked('API dispatch halted or allowance exhausted')
            count_payload = dict(model=self.model, instructions=system, input=prompt, tools=[])
            try:
                self.counts += 1
                self.emit('budget', self.state())
                count = self.transport('/responses/input_tokens', count_payload)
                self.emit('input_count', count)
                inputs = count.get('input_tokens')
                if not integer(inputs):
                    raise ApiFailure('input token count unavailable')
                if inputs > self.max_input:
                    raise OpenAICapBlocked('API input token limit exceeded')
                reserve = (inputs*max(self.rates[k] for k in ('input','cached','write_30m')) +
                           self.max_output*self.rates['output']) / Decimal(1000000)
                if self.spent + self.held + reserve > self.limit:
                    raise OpenAICapBlocked('API reservation exceeds remaining dollar allowance')
            except OpenAICapBlocked:
                raise
            except Exception:
                self.halted = True
                try:
                    self.emit('budget', self.state())
                except Exception:
                    pass
                raise ApiFailure('API input counting failed; no generation dispatched') from None
            self.calls += 1
            self.held += reserve
            # Persist reservation before network dispatch; no released funds on ambiguous failure.
            try:
                self.emit('budget', self.state())
                payload = dict(count_payload, max_output_tokens=self.max_output,
                    reasoning={'effort':'low'}, store=False, stream=False, service_tier='default',
                    tool_choice='none', truncation='disabled',
                    prompt_cache_options={'mode':'implicit','ttl':'30m'})
                self.emit('request', payload)
                response = self.transport('/responses', payload)
                self.emit('response', response)
                usage = response.get('usage') or {}
                actual = self.cost(usage)
                if usage['input_tokens'] != inputs or usage['output_tokens'] > self.max_output or actual > reserve:
                    raise ApiFailure('reported usage violates reservation')
                if response.get('model') != self.model or response.get('service_tier') != 'default':
                    raise ApiFailure('effective model or service tier differs from verified tariff')
                # Usage is chargeable even for an incomplete/refused answer.
                self.held -= reserve
                self.spent += actual
                self.emit('budget', self.state())
                if response.get('status') != 'completed':
                    raise ApiFailure('API response incomplete or failed; no retry')
                parts = []
                for item in response.get('output', []):
                    if item.get('type') == 'reasoning':
                        continue
                    if item.get('type') != 'message' or item.get('role') != 'assistant':
                        raise ApiFailure('unexpected API output item; no tools allowed')
                    for content in item.get('content', []):
                        if content.get('type') != 'output_text':
                            raise ApiFailure('API refusal or unsupported output')
                        parts.append(content['text'])
                if not parts:
                    raise ApiFailure('API returned no visible answer')
                details = usage['input_tokens_details']
                return '\n'.join(parts), dict(tokens_in=usage['input_tokens'], tokens_out=usage['output_tokens'],
                    cache_read=details['cached_tokens'], cache_write=details['cache_write_tokens'],
                    reasoning_tokens=(usage.get('output_tokens_details') or {}).get('reasoning_tokens'),
                    cost_usd=float(actual), cost_basis='reported usage × verified standard tariff; invoice unverified',
                    requested_model=self.model, model=response['model'], effective_model=response['model'])
            except Exception:
                self.halted = True
                # State excludes credentials/provider error text. Preserve any outstanding reservation.
                try:
                    self.emit('budget', self.state())
                except Exception:
                    pass
                raise ApiFailure('API generation, evidence or usage validation failed; dispatch halted') from None
