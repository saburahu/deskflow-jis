# SPDX-License-Identifier: GPL-2.0-only WITH LicenseRef-OpenSSL-Exception
"""Preserve license and attribution files from the matching Qt source tarballs."""
import pathlib, sys, tarfile
root = pathlib.Path(sys.argv[1]) / 'Qt'
for module in ('qtbase', 'qtsvg', 'qttranslations'):
    with tarfile.open(f'assets/{module}-everywhere-src-6.8.3.tar.xz', mode='r|xz') as archive:
        for item in archive:
            path = pathlib.PurePosixPath(item.name)
            if path.is_absolute() or '..' in path.parts or not item.isfile():
                continue
            if ('LICENSES' in path.parts or path.name.lower().startswith(('license', 'copying', 'copyright', 'notice', 'qt_attribution.json'))) and path.suffix.lower() in ('', '.txt', '.json', '.md', '.rst', '.html'):
                dst = root / path
                dst.parent.mkdir(parents=True, exist_ok=True)
                dst.write_bytes(archive.extractfile(item).read())
