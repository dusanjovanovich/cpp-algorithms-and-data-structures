#!/usr/bin/env python3
"""Compiles the C++ usage snippets in the Markdown docs against include/.

A ```cpp block with an #include is one snippet: its #include lines go at the top of
a file and the rest into main(). Each file is compiled with the C++ compiler in $CXX
(c++ by default), with -fsyntax-only.

    python3 scripts/check_snippets.py      exits 1 if a snippet doesn't compile
"""
import glob
import os
import re
import subprocess
import sys
import tempfile

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))


def snippets():
	for path in sorted(glob.glob(os.path.join(ROOT, '**', '*.md'), recursive=True)):
		if os.sep + 'build' + os.sep in path:
			continue
		text = open(path, encoding='utf-8').read()
		for n, block in enumerate(re.findall(r'```cpp\n(.*?)```', text, flags=re.S)):
			if '#include' in block:
				yield os.path.relpath(path, ROOT), n, block


def as_program(block):
	lines = block.split('\n')
	includes = [l for l in lines if l.startswith('#include')]
	body = [l for l in lines if not l.startswith('#include')]
	return '\n'.join(includes) + '\n\nint main() {\n' + '\n'.join('\t' + l for l in body) + '\n\treturn 0;\n}\n'


def main():
	compiler = os.environ.get('CXX', 'c++')
	failed = 0
	count = 0
	with tempfile.TemporaryDirectory() as tmp:
		for path, n, block in snippets():
			count += 1
			source = os.path.join(tmp, f'snippet{count}.cpp')
			open(source, 'w').write(as_program(block))
			result = subprocess.run([compiler, '-std=c++17', '-fsyntax-only', '-I', os.path.join(ROOT, 'include'), source],
				capture_output=True, text=True)
			if result.returncode != 0:
				failed += 1
				print(f'--- {path}, snippet {n + 1}\n{result.stderr}')
	print(f'{count - failed} of {count} snippets compile')
	return 1 if failed else 0


if __name__ == '__main__':
	sys.exit(main())
