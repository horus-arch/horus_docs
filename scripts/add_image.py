#!/usr/bin/env python3
"""
Add an image to the site: resize it and save it as WebP in docs/assets/images/.

    python3 scripts/add_image.py my_figure.png      # -> docs/assets/images/my_figure.webp
    python3 scripts/add_image.py photo.jpg --name exoskeleton --width 1200

Transparency is kept. The result must stay under 500 KB (the pre-commit large-file check); the
script says so when it does not, and a smaller --width or --quality fixes it.
"""

import argparse
import pathlib
import sys

from PIL import Image

IMAGES = pathlib.Path(__file__).resolve().parents[1] / 'docs' / 'assets' / 'images'
LIMIT = 500 * 1024


def main(argv=None):
    """
    Convert one image.

    @param argv  the arguments; None reads sys.argv.
    @return the exit code: 0 when the image was written under the size limit.
    """
    parser = argparse.ArgumentParser(description=__doc__.strip().splitlines()[0])
    parser.add_argument('image', type=pathlib.Path, help='the image to add (PNG, JPG, ...)')
    parser.add_argument('--name', help='file name without extension; default: the input name')
    parser.add_argument('--width', type=int, default=1200, help='maximum width in pixels')
    parser.add_argument('--quality', type=int, default=86, help='WebP quality, 1 to 100')
    args = parser.parse_args(argv)

    image = Image.open(args.image)
    image = image.convert('RGBA' if 'A' in image.getbands() else 'RGB')
    if image.width > args.width:
        height = round(image.height * args.width / image.width)
        image = image.resize((args.width, height), Image.LANCZOS)
    IMAGES.mkdir(parents=True, exist_ok=True)
    out = IMAGES / f'{args.name or args.image.stem}.webp'
    image.save(out, 'WEBP', quality=args.quality, method=6)
    size = out.stat().st_size
    where = out.relative_to(IMAGES.parents[2])
    print(f'{where}: {image.width} x {image.height}, {size // 1024} KB')
    print(f'use it with: ![What it shows](assets/images/{out.name})  (path relative to the page)')
    if size > LIMIT:
        print('too large: over 500 KB; try a smaller --width or --quality', file=sys.stderr)
        return 1
    return 0


if __name__ == '__main__':
    sys.exit(main())
