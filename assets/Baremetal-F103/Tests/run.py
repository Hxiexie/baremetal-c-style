"""在主机上执行真实主循环。需要 Python 3.9+ 和 GCC、Clang 或 Zig。"""
from pathlib import Path
import os, sys, tempfile, subprocess, shutil

tests = Path(__file__).resolve().parent
cc = sys.argv[1:] or [os.environ.get('CC', 'gcc')]
if not shutil.which(cc[0]):
    raise SystemExit("请指定编译器，例如 python Tests/run.py clang 或 python Tests/run.py zig cc")
with tempfile.TemporaryDirectory(prefix="baremetal-tests-") as scratch:
    for lib in ("SPL", "HAL"):
        for i, kind in enumerate(("Basic", "Monitor", "Control"), 1):
            p = tests.parent/lib/f"{lib}_0{i}_{kind}"
            app = [tests/'test.c', p/'Hardware/Key.c']
            if i > 1:
                app.extend(sorted((p/'App').glob('*.c')))
                app.append(p/'System/Serial.c')
            if i == 3:
                app.append(p/'Hardware/Feedback.c')
            inc = ['-I'+str(p/d) for d in ('App','System','User','Hardware')]
            exe = Path(scratch)/('test.exe' if os.name=='nt' else 'test')
            print(p.name, flush=True)
            subprocess.run([*cc, '-std=c99','-Wall','-Wextra','-Werror',
                            '-DEXAMPLE='+str(i), *inc, *map(str,app), '-o', str(exe)],
                           cwd=scratch, check=True)
            subprocess.run([str(exe)], cwd=scratch, timeout=10, check=True)
