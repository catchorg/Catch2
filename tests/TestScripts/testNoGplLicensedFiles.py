#!/usr/bin/env python3

#              Copyright Catch2 Authors
# Distributed under the Boost Software License, Version 1.0.
#   (See accompanying file LICENSE.txt or copy at
#        https://www.boost.org/LICENSE_1_0.txt)

# SPDX-License-Identifier: BSL-1.0

"""
This test script verifies that the Catch2 source tree does not contain
files distributed under the GNU (L)GPL. Catch2 is licensed under the
Boost Software License (see LICENSE.txt), and shipping GPL-licensed files
inside the sources makes that statement false (see issue #3022).

Usage: testNoGplLicensedFiles.py <path to Catch2 source root>
"""

import os
import re
import sys

# Directories that are not part of the distributed sources.
EXCLUDED_DIRS = {'.git', '.cache', '__pycache__'}

# The patterns are assembled from pieces so that this file does not match itself.
GPL_MARKERS = [
    re.compile(r'GNU\s+(Lesser\s+|Library\s+|Affero\s+)?' + r'General\s+Public\s+License', re.IGNORECASE),
    re.compile(r'SPDX-License-Identifier:\s*\S*' + r'GPL', re.IGNORECASE),
    re.compile(r'gnu\.org/licenses/' + r'(l|a)?gpl', re.IGNORECASE),
]


def is_build_dir(dirpath: str) -> bool:
    return os.path.isfile(os.path.join(dirpath, 'CMakeCache.txt'))


def find_gpl_files(root: str):
    this_file = os.path.realpath(__file__)
    offenders = []
    for dirpath, dirnames, filenames in os.walk(root):
        dirnames[:] = sorted(
            d for d in dirnames
            if d not in EXCLUDED_DIRS
            and not is_build_dir(os.path.join(dirpath, d))
        )
        for filename in sorted(filenames):
            path = os.path.join(dirpath, filename)
            if os.path.realpath(path) == this_file:
                continue
            try:
                with open(path, 'r', encoding='utf-8', errors='ignore') as f:
                    content = f.read()
            except OSError:
                continue
            for marker in GPL_MARKERS:
                match = marker.search(content)
                if match:
                    line = content.count('\n', 0, match.start()) + 1
                    offenders.append((os.path.relpath(path, root), line, match.group(0)))
                    break
    return offenders


def main():
    if len(sys.argv) != 2:
        print('Usage: {} <catch2-source-root>'.format(sys.argv[0]))
        return 2
    root = sys.argv[1]
    if not os.path.isfile(os.path.join(root, 'LICENSE.txt')):
        print('"{}" does not look like the Catch2 source root'.format(root))
        return 2

    with open(os.path.join(root, 'LICENSE.txt'), 'r') as f:
        if 'Boost Software License' not in f.read():
            print('LICENSE.txt does not contain the Boost Software License')
            return 1

    offenders = find_gpl_files(root)
    if offenders:
        print('Found files distributed under a GPL-family licence, but Catch2 '
              'is licensed under the Boost Software License:')
        for path, line, text in offenders:
            print('  {}:{}: {}'.format(path, line, text))
        return 1

    print('No GPL-licensed files found')
    return 0


if __name__ == '__main__':
    sys.exit(main())
