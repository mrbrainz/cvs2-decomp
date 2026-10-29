from concurrent.futures import ThreadPoolExecutor
from pathlib import Path
import tempfile
import unittest
import scratch_context_cache as cache


class CacheTests(unittest.TestCase):
    def test_invalidation_concurrency_and_no_links(self):
        with tempfile.TemporaryDirectory() as tmp:
            root=Path(tmp).resolve(); src=root/'ctx.h'; src.write_text('header')
            def one(i):
                with cache.context(root/'store',src,'tool1',['flags'],root/f'ref{i}.json') as path:
                    sidecar=path.with_suffix('.h.m2c')
                    value=int(sidecar.read_text()) if sidecar.exists() else 0
                    sidecar.write_text(str(value+1))
                    return path
            with ThreadPoolExecutor(4) as pool: paths=list(pool.map(one,range(8)))
            self.assertEqual(len(set(paths)),1)
            self.assertEqual(paths[0].with_suffix('.h.m2c').read_text(),'8')
            self.assertEqual(paths[0].stat().st_nlink,1)
            with cache.context(root/'store',src,'tool2',['flags']) as p: self.assertNotEqual(p,paths[0])
            with cache.context(root/'store',src,'tool1',['changed']) as p: self.assertNotEqual(p,paths[0])
            src.write_text('changed header')
            with cache.context(root/'store',src,'tool1',['flags']) as p: self.assertNotEqual(p,paths[0])
            self.assertEqual(paths[0].read_text(),'header')

    def test_corrupt_or_symlink_rejected(self):
        with tempfile.TemporaryDirectory() as tmp:
            root=Path(tmp).resolve(); src=root/'ctx.h'; src.write_text('header')
            (root/'link').symlink_to(root,target_is_directory=True)
            with self.assertRaises(ValueError):
                with cache.context(root/'link',src,'tool',[]): pass
            with cache.context(root/'store',src,'tool',[]) as path: pass
            path.chmod(0o644); path.write_text('corrupt')
            with self.assertRaises(ValueError):
                with cache.context(root/'store',src,'tool',[]): pass


if __name__=='__main__': unittest.main()
