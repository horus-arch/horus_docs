# Writing Documentation

How this site is built, how to preview it, and how to add pages, images, API links and interface
examples. The Markdown features (notes, tabs, diagrams, cards, ...) are in the
[Markdown Reference](markdown.md).

## Where each thing is written

| Layer | Content | Source |
|---|---|---|
| Guides | getting started, concepts, tutorials, configuration, development | this repository (`horus_docs`), by hand. The code of the pages is in packages that build, in `examples/tutorials/` |
| Package pages | what a package does, its nodes, interfaces, parameters, an example | the package `README.md` in the horus repository |
| The contract of a device | what a driver must do | `CONTRACT.md` in the horus repository |
| Interfaces | one page per message, service and action | the `.msg`, `.srv`, `.action` files and their comments, plus a hand-written example in `examples/interfaces/` |
| C++ API | every namespace, class, function and member | the code comments, through the `Doxyfile` of horus |

A fact is written in one place. The contract, package pages, interface pages and the API are generated at every
build from a checkout of horus and never committed here (`macros/main.py`). Device and sensor
repositories document themselves in their own README; this site only links to them.

## Set up, once

The site needs Python, Doxygen and a checkout of horus next to this repository. Either install them
(below), or use the [container](#in-a-container), which has everything.

```bash
sudo apt install doxygen
cd ~/Development                                  # the folder that holds horus_docs
git clone https://github.com/horus-arch/horus.git    # skip if horus is already there
cd horus_docs
python3 -m venv .venv && . .venv/bin/activate
pip install -r requirements.txt
pre-commit install                                # the checks run on every commit
```

The horus checkout is found at `../horus`; another place is given with `HORUS_SRC=/path/to/horus`.

## Preview and build

```bash
. .venv/bin/activate
mkdocs serve        # live preview on http://127.0.0.1:8000/horus_docs/, rebuilt on every save
mkdocs build        # the site, in site/
```

**Without internet.** Only the set-up needs it. After that both commands work offline, and so does the search. Two things come from
the internet when a page is open: the script that draws the diagrams, and the fonts. Without it a diagram is shown as its text.

### In a container

The `Dockerfile` (Ubuntu 24.04, Doxygen and the pinned Python tools, as CI) builds and serves the
site with nothing installed but Docker. horus is mounted next to it:

```bash
docker build --build-arg user=$(id -un) --build-arg uid=$(id -u) -t horus_docs .   # once
docker run --rm -v .:/docs -v ../horus:/horus horus_docs mkdocs build
docker run --init --rm -it -v .:/docs -v ../horus:/horus -p 127.0.0.1:8000:8000 horus_docs \
  mkdocs serve --dev-addr 0.0.0.0:8000      # http://127.0.0.1:8000/horus_docs/, Ctrl+C stops it
```

In VS Code, **Dev Containers: Reopen in Container** opens the repository inside the same image
(`.devcontainer/devcontainer.json`), with horus mounted at `/horus`; then run `mkdocs serve --dev-addr
0.0.0.0:8000` in its terminal.

The build is strict. It fails, locally and in CI, on:

- a broken link, a missing anchor, or a page left out of the navigation;
- an interface without a comment at the top, or a constant or field without one;
- a service, action or standalone message without an example (see [Interfaces](#interfaces));
- an `api()` name that is not in the C++ API;
- a missing horus checkout or a missing `doxygen`.

## Add a page

1. Pick the tab by what the page is for:

    | Tab | For |
    |---|---|
    | Getting Started | installing HORUS, the first run, the page of the operator, what to do when something fails |
    | Concepts | how HORUS thinks: the parts, the modes, the person. It explains, and has nothing to do step by step |
    | Set Up Your Device | the guide from a URDF to an experiment, with one example on all its pages |
    | Tutorials | doing one thing step by step: a plugin, a protocol, a calibration, a trial |
    | Configuration & Development | every package, the contract of a device, the interfaces, the API |
    | Community | contributing: code, documentation, roadmap, talks |
    | Devices Using HORUS | one entry per public device or sensor repository |
    | About & Contact | the license, and where to ask |

2. Write the page as Markdown in that tab's folder under `docs/`, starting with one `# Title`.
3. Add it to the `.nav.yml` of that folder, where it should appear:

    ```yaml
    nav:
      - index.md
      - Writing a New Generator: writing_a_generator.md
    ```

4. Check it with `mkdocs serve`.

Write short sentences, one fact in one place, and link instead of repeating. A command block shows
the command and, under it, what the reader should see.

## Add an image

Images live in `docs/assets/images/` as WebP, under 500 KB (larger files fail the pre-commit check).
The script resizes and converts, and keeps transparency:

```bash
python3 scripts/add_image.py my_figure.png                 # -> docs/assets/images/my_figure.webp
python3 scripts/add_image.py photo.jpg --name exoskeleton --width 1200
```

The site has a dark mode and a light mode, its inverse (the switch in the header); the logo turns
black in light mode. A figure with a transparent background reads in both; a screenshot keeps its
own background.
Then use it with a path relative to the page, and always with a text that says what it shows:

```markdown
![An exoskeleton on the test bench](../assets/images/exoskeleton.webp){ width="480" }
```

Diagrams are better written as text, with Mermaid (see the [Markdown Reference](markdown.md#diagrams)):
they stay editable and follow the site colors.

## Show code

The code of a page is never typed into it. It is a file in `examples/`, which is built and run, and the page shows it:

````markdown
```cpp title="src/swing.cpp"
;--8<-- "tutorials/my_study/src/swing.cpp"
```
````

A file that does not exist fails the build. The output under a command is copied from a terminal.

## Link to the API

A guide links a class, namespace or member to its API page with the `api()` macro:

{% raw %}
```markdown
The executor of every node is {{ api('horus_common::Executor') }}.
```
{% endraw %}

renders as: the executor of every node is {{ api('horus_common::Executor') }}. A name that is not in
the API fails the build.

## A package README

Each package of horus has a `README.md`, which becomes its page. Its sections, Use, How it works, Interface, Extend and
Test, are in [CONTRIBUTING.md](https://github.com/horus-arch/horus/blob/main/CONTRIBUTING.md#readme-of-a-package).

Relative links in a README point to GitHub on the site, so they work in both places.

## Interfaces

Each message, service and action gets its page from its file: the comment at the top describes it,
and the comment on or above a constant or field describes that line. The build fails when a file
has no top comment or a constant or field has none.

Every service, every action and every message published on its own also needs a hand-written
example in `examples/interfaces/<package>/<Name>.md`: how to call, send or watch it, with the real
topic, service or action name. A message that is only a part of others (used as a field type) needs
none; its page lists where it is used instead. A missing example fails the build. The format is in
[`examples/interfaces/README.md`](https://github.com/horus-arch/horus_docs/blob/main/examples/interfaces/README.md).

## Before a pull request

```bash
pre-commit run -a     # file checks, spelling, workflow schema, Python style
mkdocs build          # the strict build
```

CI runs the same two on every change (the lint and docs workflows), weekly, and by hand.

## Done means documented

A package enters the horus repository with its README, its comments (checked by `colcon test`), its
interface comments and examples, and the guide pages it changes. The site builds without warnings.
