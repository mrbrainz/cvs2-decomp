"""R60 offline protocol, billing reservations, credential and error handling."""
from copy import deepcopy
from datetime import date
from decimal import Decimal
import json
from types import SimpleNamespace
import unittest
from unittest.mock import Mock, patch
import urllib.error

import match_openai_api as a
import match_daemon as daemon


class ApiTest(unittest.TestCase):
    def setUp(self):
        self.prices=dict(a.SOL_PRICES, reviewed=date.today().isoformat())
        self.response=dict(status='completed',model='gpt-6.1-sol',service_tier='default',
            usage=dict(input_tokens=100,input_tokens_details=dict(cached_tokens=20,cache_write_tokens=30),
                       output_tokens=40,output_tokens_details=dict(reasoning_tokens=10)),
            output=[dict(type='message',role='assistant',content=[dict(type='output_text',text='answer')])])

    def backend(self,response=None,**kwargs):
        transport=Mock(side_effect=[dict(input_tokens=100),response or self.response])
        backend=a.ApiBackend('gpt-6.1-sol',kwargs.pop('max_usd','.10'),kwargs.pop('max_calls',4),
                             prices=self.prices,transport=transport,**kwargs)
        return backend,transport

    def test_minimal_payload_cache_writes_and_reasoning_not_double_counted(self):
        backend,http=self.backend()
        reply,usage=backend('target prompt','matching instructions')
        self.assertEqual(reply,'answer'); self.assertEqual(usage['tokens_in'],100)
        self.assertEqual(usage['cache_read'],20); self.assertEqual(usage['cache_write'],30)
        self.assertEqual(usage['reasoning_tokens'],10); self.assertEqual(usage['tokens_out'],40)
        self.assertEqual(backend.spent,Decimal('.000577')); self.assertEqual(backend.held,0)
        counted=http.call_args_list[0].args[1]; generated=http.call_args_list[1].args[1]
        for key in ('model','instructions','input','tools'):
            self.assertEqual(counted[key],generated[key])
        self.assertEqual(generated['tools'],[]); self.assertEqual(generated['tool_choice'],'none')
        self.assertFalse(generated['store']); self.assertFalse(generated['stream'])
        self.assertEqual(generated['reasoning'],dict(effort='low'))
        self.assertEqual(generated['service_tier'],'default')
        self.assertEqual(generated['max_output_tokens'],4096)
        self.assertNotIn('previous_response_id',generated)
        self.assertEqual(usage['effective_model'],'gpt-6.1-sol')

    def test_reservation_blocks_generation_before_overspend(self):
        backend,http=self.backend(max_usd='.01')
        with self.assertRaises(daemon.OpenAICapBlocked):backend('p','s')
        self.assertEqual(http.call_count,1); self.assertEqual(backend.calls,0)
        self.assertEqual(backend.spent,0)

    def test_zero_and_call_limit_block_even_counting(self):
        for limits in (dict(max_usd='0'),dict(max_calls=0)):
            backend,http=self.backend(**limits)
            with self.assertRaises(daemon.OpenAICapBlocked):backend('p','s')
            http.assert_not_called()
        backend,http=self.backend(max_calls=1)
        backend('p','s')
        with self.assertRaises(daemon.OpenAICapBlocked):backend('p','s')
        self.assertEqual(http.call_count,2)

    def test_input_limit_and_bad_count_never_generate(self):
        for count in (10001,None,-1,True):
            backend,http=self.backend(); http.side_effect=[dict(input_tokens=count)]
            with self.assertRaises((daemon.OpenAICapBlocked,a.ApiFailure)):backend('p','s')
            self.assertEqual(http.call_count,1)

    def test_unknown_usage_holds_reservation_and_prevents_retry(self):
        for change in ('usage','cache_write','bad_cache','too_much_output','count_drift','long_cache'):
            response=deepcopy(self.response)
            if change=='usage':response.pop('usage')
            elif change=='cache_write':response['usage']['input_tokens_details'].pop('cache_write_tokens')
            elif change=='bad_cache':response['usage']['input_tokens_details']['cached_tokens']=101
            elif change=='too_much_output':response['usage']['output_tokens']=4097
            elif change=='count_drift':response['usage']['input_tokens']=101
            elif change=='long_cache':response['usage']['input_tokens_details']['cache_write_tokens_details']=dict(ttl_30m_tokens=29,ttl_12h_tokens=1)
            backend,http=self.backend(response)
            with self.subTest(change=change), self.assertRaises(a.ApiFailure):backend('p','s')
            self.assertGreater(backend.held,0); self.assertTrue(backend.halted)
            with self.assertRaises(daemon.OpenAICapBlocked):backend('p','s')
            self.assertEqual(http.call_count,2)

    def test_incomplete_response_settles_known_cost_then_stops(self):
        response=deepcopy(self.response); response['status']='incomplete'
        backend,http=self.backend(response)
        with self.assertRaises(a.ApiFailure):backend('p','s')
        self.assertEqual(backend.spent,Decimal('.000577')); self.assertEqual(backend.held,0)
        with self.assertRaises(daemon.OpenAICapBlocked):backend('p','s')

    def test_model_tier_refusal_and_tool_output_fail_closed(self):
        for change in ('model','tier','refusal','tools'):
            response=deepcopy(self.response)
            if change=='model':response['model']='different-model'
            elif change=='tier':response['service_tier']='priority'
            elif change=='refusal':response['output'][0]['content']=[dict(type='refusal',refusal='no')]
            else:response['output']=[dict(type='function_call',name='shell')]
            backend,http=self.backend(response)
            with self.subTest(change=change), self.assertRaises(a.ApiFailure):backend('p','s')
            self.assertTrue(backend.halted)

    def test_http_exception_never_echoes_provider_body_or_key(self):
        backend,http=self.backend(); http.side_effect=[dict(input_tokens=100),RuntimeError('SENSITIVE-KEY')]
        with self.assertRaises(a.ApiFailure) as caught:backend('p','s')
        self.assertNotIn('SENSITIVE',str(caught.exception)); self.assertGreater(backend.held,0)
        backend,http=self.backend(); http.side_effect=RuntimeError('SENSITIVE-KEY')
        with self.assertRaises(a.ApiFailure) as caught:backend('p','s')
        self.assertNotIn('SENSITIVE',str(caught.exception)); self.assertEqual(backend.calls,0)

    def test_observer_failure_cannot_leak_secret_or_trigger_dispatch(self):
        observer=Mock(side_effect=RuntimeError('SENSITIVE-KEY'))
        backend,http=self.backend(observer=observer)
        with self.assertRaises(a.ApiFailure) as caught:backend('p','s')
        self.assertNotIn('SENSITIVE',str(caught.exception)); http.assert_not_called()

    def test_missing_credentials_and_unverified_configuration(self):
        with patch.dict(a.os.environ,{},clear=True):
            with self.assertRaisesRegex(ValueError,'OPENAI_API_KEY'):
                a.ApiBackend('gpt-6.1-sol','.10',1,prices=self.prices)
        for kwargs in (dict(model='other'),dict(max_usd='NaN'),dict(max_calls=True),dict(max_input_tokens=272001),
                       dict(max_output_tokens=4097),dict(prices=dict(self.prices,reviewed='2000-01-01'))):
            values=dict(model='gpt-6.1-sol',max_usd='.10',max_calls=1,prices=self.prices,transport=Mock());values.update(kwargs)
            with self.subTest(kwargs=kwargs), self.assertRaises(ValueError):a.ApiBackend(**values)

    def test_transport_fixed_origin_scrubs_response_and_refuses_redirects(self):
        response=Mock();response.__enter__=Mock(return_value=response);response.__exit__=Mock(return_value=False)
        response.read.return_value=json.dumps(dict(text='SENSITIVE-KEY')).encode()
        opener=Mock();opener.open.return_value=response
        with patch.object(a.urllib.request,'build_opener',return_value=opener):
            transport=a.https_transport('SENSITIVE-KEY')
        result=transport('/responses',{'input':'prompt'})
        self.assertEqual(result['text'],'[REDACTED]')
        request=opener.open.call_args.args[0]
        self.assertEqual(request.full_url,'https://api.openai.com/v1/responses')
        self.assertEqual(request.get_header('Authorization'),'Bearer SENSITIVE-KEY')
        self.assertIsNone(a.NoRedirect().redirect_request(None,None,None,None,None,None))
        with self.assertRaises(a.ApiFailure):transport('https://evil.invalid',{})
        opener.open.side_effect=urllib.error.HTTPError(request.full_url,401,'SENSITIVE-KEY',{},None)
        with self.assertRaisesRegex(a.ApiFailure,'401') as caught:transport('/responses',{})
        self.assertNotIn('SENSITIVE',str(caught.exception))

    def test_r18_cost_reporting_contract(self):
        backend,http=self.backend()
        with patch.dict(daemon.BACKENDS,{'api-test':backend}), patch.dict(daemon.BACKEND_VENDORS,{'api-test':'openai'}):
            cap=daemon.OpenAIBudget(.10)
            reply,usage=cap.wrap('api-test')('p','s')
        self.assertAlmostEqual(cap.spent,.000577)
        self.assertTrue(backend.reports_cost_usd)

    def test_shared_backend_serializes_reservations_and_call_cap(self):
        from concurrent.futures import ThreadPoolExecutor
        backend,http=self.backend(max_calls=1)
        def invoke():
            try:
                backend('p','s');return 'complete'
            except daemon.OpenAICapBlocked:
                return 'blocked'
        with ThreadPoolExecutor(max_workers=2) as pool:
            values=list(pool.map(lambda _:invoke(),range(2)))
        self.assertCountEqual(values,['complete','blocked'])
        self.assertEqual(http.call_count,2);self.assertEqual(backend.calls,1)

    def test_reservation_evidence_failure_halts_without_leaking_callback_error(self):
        calls=[]
        def observe(event,value):
            calls.append(event)
            if event=='budget' and len(calls)>2:
                raise RuntimeError('SENSITIVE-KEY')
        backend,http=self.backend(observer=observe)
        with self.assertRaises(a.ApiFailure) as caught:backend('p','s')
        self.assertEqual(http.call_count,1)  # Count only; reservation could not be persisted.
        self.assertGreater(backend.held,0);self.assertTrue(backend.halted)
        self.assertNotIn('SENSITIVE',str(caught.exception))
