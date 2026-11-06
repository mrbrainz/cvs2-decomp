# Minimal direct OpenAI API backend (R60)

`tools/match_openai_api.py` exposes an opt-in `ApiBackend(prompt, system)` factory
compatible with the daemon backend contract. It sends only matching instructions
and prepared target evidence through the Responses API. No CLI setup prompt,
apps, skills, tools, conversation history or automatic fallback is attached.
Production BACKENDS and routing defaults are unchanged. The prototype is currently
used only by the separately gated `tools/match_api_bench.py` comparison.

## Official contract verified 2026-10-29

- [Token counting](https://developers.openai.com/api/docs/guides/token-counting):
  count the formatted model input before generation, including instructions and
  message boundaries. The count payload and generation payload share the same
  model, instructions, input and empty tool list.
- [Reasoning and output limits](https://developers.openai.com/api/docs/guides/reasoning):
  use low effort and `max_output_tokens` to bound reasoning plus visible output.
  Reasoning tokens are already part of output usage and are never added twice.
- [GPT-6.1 Sol model/prices](https://developers.openai.com/api/docs/models/gpt-6.1-sol)
  and [pricing](https://developers.openai.com/api/docs/pricing): standard short-input
  rates per million tokens are $2 input, $0.10 cache reads, $2.50 30-minute cache
  writes and $10 output. The pilot caps input at 10,000 tokens, below the model's
  long-context surcharge threshold. Only this explicitly priced model is supported;
  no substitute is chosen if it is unavailable.
- [Prompt caching](https://developers.openai.com/api/docs/guides/prompt-caching):
  request implicit caching with 30-minute writes. Read/write counters are disjoint;
  cache writes are priced separately rather than treated as ordinary input.

The frozen card records model, source and review date. It expires after seven
days and requires fresh verification, not silent reuse. Rates are a local tariff
snapshot, not proof of invoice charges, account discounts, tax or future prices.

## Credential and transport boundaries

Only the running process's `OPENAI_API_KEY` supplies credentials. There is no key
CLI argument, source/config key, automatic .env loading, or reuse of ChatGPT's
CLI login token. Do not paste a key into chat. Configure the environment securely
for the process that will run the comparison; the current assistant session has
no OPENAI_API_KEY. No credentials or network access are needed for preparation/tests.

Transport uses Python's standard library; no SDK or install is needed. Requests
go only to `https://api.openai.com/v1/responses/input_tokens` and `/responses`.
Alternate base URLs, proxies, redirects, automatic retries, background requests,
streaming and provider-side response storage are not enabled. Service tier is
explicitly `default`; tools are empty and tool choice is `none`. Errors do not
print provider bodies, request headers, keys or underlying exception text.
Successful responses are scrubbed for the exact bearer secret before evidence
leaves transport. Raw request evidence excludes Authorization headers.

## Dispatch and generation-spend controls

The backend independently enforces generation count, input-count request count,
input/output limits and a Decimal dollar ledger. One lock serializes counting,
reservation, generation and settlement even if the same backend is shared by
threads. The adapter reports usage-derived `cost_usd` and advertises the R18 cost
reporting contract; existing R18 caps can wrap it, but its own reservation controls
are required for this pilot. No API backend is registered in production routing.

1. Refuse calls when halted, counts/calls are exhausted or no dollars remain.
2. Count formatted input with the API; refuse unknown counts or input over 10,000.
3. Before generation, reserve counted input at the highest configured input/cache
   rate plus all 4,096 permitted output tokens at the output rate. Refuse if that
   reservation would exceed remaining approved dollars. Persist reservation state
   before dispatch. Count requests are bounded separately by the same call limit.
4. Validate returned model/service tier, exact counted input, output limit and
   complete ordinary/cache-read/cache-write usage. Settle at the frozen rates;
   release unused reservation only when usage and tariff identity are known.
5. A timeout, HTTP/transport failure, missing billing counters, unexpected model,
   tool/refusal output or unsupported usage stops further generation. Ambiguous
   billing retains the full reservation. A known charged incomplete answer settles
   its cost but still halts; it is never silently retried.

Cost is `(input - reads - writes) × input_rate + reads × read_rate + writes ×
write_rate + output × output_rate`, divided by one million. Input excluding cache
reads still includes cache writes and is not itself a billing amount. The local
reservation bounds generation under the verified tariff; it cannot enforce a
provider invoice, changed tariff or charges from unrelated processes. Token-count
requests are explicitly included in the approved network scope; no separate
endpoint fee is imputed without billing evidence. CLI subscription usage remains
separate, with unknown dollar cost.

## Prepared controlled comparison

The harness reuses R59's single-target JSON reply protocol, exact-prefix evidence
formatter, per-target owner/token/scratch validation, attempt budgets and compiler
feedback. Both modes are single-target requests: this isolates API transport from
CLI agent overhead rather than mixing in request batching. R20 gates, source and
queue are untouched. Integrated-match efficiency is explicitly unmeasured.

Prepare a new ignored directory (local seed compilation, zero network calls):

```sh
python3 tools/match_api_bench.py prepare try/r60_api_benchmark_new \
  --model gpt-6.1-sol --attempts 2 \
  --target pl01/cmd_abise_ck --target pl01/cmd_sippu_ck
```

Actual frozen preparation: `try/r60_api_benchmark`. Seeds, asm, initial diff
feedback and model instructions match the R59 single-target setup; seed scores
are 19/21. Each arm starts from those same original seeds, then receives feedback
from its own candidates for up to two attempts per target. Requested model is
`gpt-6.1-sol`, low effort, with an explicit API output cap. CLI effective model
identity may be absent; API identity must match the card exactly or dispatch halts.
The extra CLI context/output policy means this is not a claim of identical full
inference requests. No model substitution or integration is authorized.

Proposed scope, not yet approved:

| Resource | Maximum |
|---|---:|
| API generations | 4 |
| API input-count requests | 4 |
| CLI launches on ChatGPT plan | 4 |
| Input tokens per API generation | 10,000 |
| Output tokens per API generation, including reasoning | 4,096 |
| API generation reservation at verified rates | $0.26384 |
| Proposed API dollar allowance | $0.30 |
| Network/CLI timeout per request | 180 seconds |

This is up to eight generation/CLI dispatches plus four token-count requests;
successful targets reduce actual calls. The frozen manifest and backend caps
prevent transferring unused attempts across targets. Compiler scoring has its
existing standalone timeout. Both API credentials and an explicit dollar/call
allowance are required before running; approval for earlier R58/R59 runs is spent.

After those prerequisites are satisfied, the prepared command is:

```sh
python3 tools/match_api_bench.py run try/r60_api_benchmark \
  --max-usd 0.30 --allow-calls 8
```

The flags enforce configured limits and do not themselves grant human approval.
Missing credentials or insufficient allowance fail before any CLI launch. Existing
live output directories refuse reruns, preventing accidental duplicate spend.

Evidence stays in ignored `live/`: raw CLI JSONL/stderr, API count/request/response
JSON without credentials, API reservation ledger, per-request token/cost/model
metadata, candidate C and compiler feedback. API errors preserve safe budget state
and stop without retry. Backend wall time includes token counting on API calls
and excludes compiler scoring; CLI runs first, so cache/order effects limit timing
claims. Costs are calculated from response usage and verified prices; actual
invoice reconciliation remains unverified. Zero matches yield null ratios, and
no-integration scope yields null tokens per integrated match. R60 remains open
until a separately approved live comparison and recorded adoption decision; no
production migration has occurred.
