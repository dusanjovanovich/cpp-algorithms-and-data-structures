#!/usr/bin/env python3
"""Checks every relative link in the repository's Markdown: the file or folder exists,
and a #anchor names a heading in the target (GitHub's heading slugs).

    python3 scripts/check_links.py      exits 1 and lists the broken links
"""
import os
import re
import subprocess
import sys

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
LINK = re.compile(r'(?<!!)\[[^\]]*\]\(([^)\s]+)(?:\s+"[^"]*")?\)')


def slug(heading):
	text = re.sub(r'`|\*', '', heading.strip().lower())
	text = re.sub(r'\[([^\]]*)\]\([^)]*\)', r'\1', text)
	text = re.sub(r'[^\w\- ]', '', text)
	return text.replace(' ', '-')


def anchors(path):
	found, counts, fenced = set(), {}, False
	for line in open(path, encoding='utf-8'):
		if line.lstrip().startswith('```'):
			fenced = not fenced
			continue
		match = re.match(r'#{1,6}\s+(.*?)\s*#*\s*$', line)
		if match and not fenced:
			base = slug(match.group(1))
			n = counts.get(base, 0)
			counts[base] = n + 1
			found.add(base if n == 0 else f'{base}-{n}')
	return found


def markdown_files():
	out = subprocess.check_output(['git', 'ls-files', '--cached', '--others', '--exclude-standard', '*.md'], cwd=ROOT)
	return [f for f in out.decode().split('\n') if f]


def main():
	broken = []
	for name in markdown_files():
		path = os.path.join(ROOT, name)
		text = open(path, encoding='utf-8').read()
		text = re.sub(r'```.*?```', '', text, flags=re.S)	# links in code aren't links
		text = re.sub(r'`[^`\n]*`', '', text)
		for target in LINK.findall(text):
			if re.match(r'[a-z]+:', target):	# http:, https:, mailto:
				continue
			file, _, anchor = target.partition('#')
			resolved = os.path.normpath(os.path.join(os.path.dirname(path), file)) if file else path
			if not os.path.exists(resolved):
				broken.append(f'{name}: {target} (no such file)')
			elif anchor and (os.path.isdir(resolved) or not resolved.endswith('.md')):
				broken.append(f'{name}: {target} (an anchor into a non-Markdown target)')
			elif anchor and anchor not in anchors(resolved):
				broken.append(f'{name}: {target} (no heading #{anchor})')
	for line in broken:
		print(line)
	print(f'{len(broken)} broken links' if broken else 'every relative link resolves')
	return 1 if broken else 0


if __name__ == '__main__':
	sys.exit(main())
