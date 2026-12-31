# horus_docs

The source of the HORUS documentation site, built with MkDocs Material. How it is organised and how to add a page:
[docs/community/documentation.md](docs/community/documentation.md).

## Read it on your own computer

It is built from a checkout of [horus](https://github.com/horus-arch/horus) next to this
repository (or the folder in `HORUS_SRC`), and needs `doxygen` for the API pages.

```bash
sudo apt install doxygen
python3 -m venv .venv && . .venv/bin/activate
pip install -r requirements.txt
pre-commit install  # the checks run on every commit
mkdocs serve        # live preview on http://127.0.0.1:8000/horus_docs/
```

Only the set-up needs the internet. After that `mkdocs serve` works offline, but for the diagrams: a script from the internet
draws them, and without it they are shown as text.

Or, with only Docker installed (the same tools in a container; VS Code users can also
**Reopen in Container**):

```bash
docker build --build-arg user=$(id -un) --build-arg uid=$(id -u) -t horus_docs .
docker run --init --rm -it -v .:/docs -v ../horus:/horus -p 127.0.0.1:8000:8000 horus_docs \
  mkdocs serve --dev-addr 0.0.0.0:8000
```

## Write

The guide for writing pages, images, API links and interface examples is
[docs/community/documentation.md](docs/community/documentation.md); every Markdown feature the site
supports is in [docs/community/markdown.md](docs/community/markdown.md).
