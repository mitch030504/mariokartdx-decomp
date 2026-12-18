#!/usr/bin/env python3
"""Syntax-only compile check for the reconstructed sources.

Resolves quoted includes inside this tree only (never to a system header, so a
reconstructed `string.h` cannot shadow the real one) and runs
`g++ -m32 -std=c++17 -fsyntax-only` on each given .cpp (default: all of src/).

Usage: python3 tools/syntax-check.py [src/foo/bar.cpp ...]
Exit: 0 when every checked file compiles, 1 otherwise.
"""
import os
import re
import subprocess
import sys

REPO = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))

by_name = {}
for dirpath, dirnames, filenames in os.walk(os.path.join(REPO, 'include')):
    for f in filenames:
        if f.endswith(('.h', '.hpp')):
            by_name.setdefault(f, []).append(os.path.join(dirpath, f))

QUOTED = re.compile(r'^\s*#\s*include\s+"([^"]+)"', re.M)


def resolve(inc, from_dir):
    cand = os.path.normpath(os.path.join(from_dir, inc))
    if os.path.isfile(cand):
        return cand
    cand = os.path.join(REPO, 'include', inc)
    if os.path.isfile(cand):
        return cand
    matches = by_name.get(os.path.basename(inc), [])
    if matches:
        fam = from_dir.replace(REPO + '/include/mkdx/', '').split('/')[0]
        for m in matches:
            if f'/include/mkdx/{fam}/' in m:
                return m
        return matches[0]
    return None


def include_dirs(full):
    incdirs = {os.path.join(REPO, 'include'), os.path.dirname(full)}
    queue = [(d, os.path.join(d, h)) for d in list(incdirs) if os.path.isdir(d)
             for h in os.listdir(d) if h.endswith(('.h', '.hpp'))]
    queue.append((os.path.dirname(full), full))
    seen = set()
    while queue:
        from_dir, path = queue.pop()
        if path in seen:
            continue
        seen.add(path)
        try:
            text = open(path, encoding='utf-8', errors='replace').read()
        except OSError:
            continue
        for inc in QUOTED.findall(text):
            r = resolve(inc, from_dir)
            if r:
                incdirs.add(os.path.dirname(r))
                queue.append((os.path.dirname(r), r))
    return sorted(incdirs)


def main(argv):
    targets = argv[1:]
    if not targets:
        for dirpath, dirnames, filenames in os.walk(os.path.join(REPO, 'src')):
            dirnames.sort()
            targets.extend(os.path.join(dirpath, f) for f in sorted(filenames) if f.endswith('.cpp'))
    failed = 0
    for full in targets:
        full = os.path.abspath(full)
        flags = ['-I' + d for d in include_dirs(full)]
        p = subprocess.run(['g++', '-m32', '-std=c++17', '-fsyntax-only', '-w'] + flags + [full],
                           cwd=REPO)
        if p.returncode:
            failed += 1
            print(f'FAIL {os.path.relpath(full, REPO)}')
        else:
            print(f'PASS {os.path.relpath(full, REPO)}')
    print(f'\n{len(targets) - failed}/{len(targets)} passed')
    return 1 if failed else 0


if __name__ == '__main__':
    sys.exit(main(sys.argv))
