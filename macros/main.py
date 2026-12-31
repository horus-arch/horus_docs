"""
Pages generated from the horus code, for the macros plugin (as docs.nav2.org's macros/main.py).

Everything runs in define_env, the one hook Zensical also calls:

- the C++ API: horus's own Doxyfile, run into docs/api/ (published at /api/);
- the package pages: each package README of horus, copied into
  docs/configuration_and_development/packages/ with its relative links pointed at GitHub;
- the contract with a device: CONTRACT.md of horus with its drawing, in
  docs/configuration_and_development/;
- the interface pages: one page per message, service and action, with its fields and comments,
  in docs/configuration_and_development/interfaces/;
- the api() macro: `{{ api('horus_common::Executor') }}` becomes a link to that API page.

The horus checkout is the folder in HORUS_SRC, else ../horus, else src/horus. Generated files are
git-ignored and rewritten only when their content changes, so `mkdocs serve` does not loop.
"""

import os
import pathlib
import re
import subprocess
import xml.etree.ElementTree as ET

SKIP_DIRS = {'build', 'install', 'log', '.git', 'doxygen'}
REPO_BLOB = 'https://github.com/horus-arch/horus/blob/main'
LINK = re.compile(r'(\]\()([^)\s]+)(\))')


def find_horus(project_dir):
    """
    Find the horus checkout to document.

    @param project_dir  the folder of mkdocs.yml.
    @return the checkout folder.
    """
    candidates = [
        os.environ.get('HORUS_SRC'),
        project_dir.parent / 'horus',
        project_dir / 'src' / 'horus',
    ]
    for candidate in candidates:
        if candidate and (pathlib.Path(candidate) / 'horus' / 'package.xml').is_file():
            return pathlib.Path(candidate).resolve()
    raise RuntimeError('no horus checkout: set HORUS_SRC, or clone horus next to horus_docs')


def write_if_changed(path, text):
    """
    Write a file only when its content changes.

    @param path  the file.
    @param text  the new content.
    """
    path.parent.mkdir(parents=True, exist_ok=True)
    if not path.is_file() or path.read_text() != text:
        path.write_text(text)


def source_files(src):
    """
    List the files the API is built from.

    @param src  the horus checkout.
    @return the headers and the Doxyfile.
    """
    files = [src / 'Doxyfile']
    for path in src.rglob('*.h*'):
        if path.suffix in ('.h', '.hpp') and not SKIP_DIRS & set(path.relative_to(src).parts):
            files.append(path)
    return files


def run_doxygen(src, api_dir, tag_file, logo):
    """
    Run horus's Doxyfile into api_dir, unless the output is newer than every source.

    @param src       the horus checkout.
    @param api_dir   where the HTML goes (docs/api).
    @param tag_file  where the tag file goes.
    @param logo      the logo shown in the header of the API pages.
    """
    if tag_file.is_file() and (api_dir / 'index.html').is_file():
        newest = max(path.stat().st_mtime for path in source_files(src) + [logo])
        if tag_file.stat().st_mtime > newest:
            return
    api_dir.mkdir(parents=True, exist_ok=True)
    tag_file.parent.mkdir(parents=True, exist_ok=True)
    overrides = (
        f'\nOUTPUT_DIRECTORY = "{api_dir}"\nHTML_OUTPUT = .\nGENERATE_TAGFILE = "{tag_file}"\n'
        f'PROJECT_LOGO = "{logo}"\n'
    )
    config = (src / 'Doxyfile').read_text() + overrides
    subprocess.run(['doxygen', '-'], input=config, text=True, check=True, cwd=src)


def packages(src):
    """
    Find the packages of the horus checkout.

    @param src  the horus checkout.
    @return (name, description, folder relative to src) per package, sorted by name.
    """
    found = []
    for manifest in src.rglob('package.xml'):
        folder = manifest.parent.relative_to(src)
        if SKIP_DIRS & set(folder.parts):
            continue
        root = ET.parse(manifest).getroot()
        description = ' '.join((root.findtext('description') or '').split())
        found.append((root.findtext('name'), description, folder))
    return sorted(found)


def absolute_links(text, folder):
    """
    Point the relative links of a file of horus at GitHub.

    @param text    the Markdown.
    @param folder  the folder of the file, relative to the horus checkout.
    @return the Markdown with absolute links.
    """

    def absolute(match):
        target = match.group(2)
        if re.match(r'^([a-z]+:|#|/)', target):
            return match.group(0)
        path = (folder / target).as_posix()
        return f'{match.group(1)}{REPO_BLOB}/{path}{match.group(3)}'

    return LINK.sub(absolute, text)


def write_contract_page(src, out):
    """
    Write the page of the contract with a device, and its drawing next to it.

    @param src  the horus checkout.
    @param out  the folder of the page.
    """
    drawing = 'doc/device_interfaces.svg'
    page = (src / 'CONTRACT.md').read_text().replace(f']({drawing})', '](contract.svg)')
    here = '](contract.svg)'
    text = here.join(absolute_links(part, pathlib.Path()) for part in page.split(here))
    edit = f'{REPO_BLOB.replace("/blob/", "/edit/")}/CONTRACT.md'
    write_if_changed(
        out / 'contract.md', f'---\nrender_macros: false\nedit_url: {edit}\n---\n\n{text}'
    )
    write_if_changed(out / 'contract.svg', (src / drawing).read_text())


def package_page(src, name, folder):
    """
    Turn a package README into a page: relative links point at GitHub, a source line is added.

    @param src     the horus checkout.
    @param name    the package name.
    @param folder  the package folder, relative to src.
    @return the page text.
    """
    body = absolute_links((src / folder / 'README.md').read_text(), folder)
    tree = f'{REPO_BLOB.replace("/blob/", "/tree/")}/{folder.as_posix()}'
    source = f'\nSource code on [GitHub]({tree}).\n'
    lines = body.split('\n', 1)
    body = lines[0] + '\n' + source + (lines[1] if len(lines) > 1 else '')
    edit = f'{REPO_BLOB.replace("/blob/", "/edit/")}/{folder.as_posix()}/README.md'
    return f'---\nrender_macros: false\nedit_url: {edit}\n---\n\n{body}'


def write_package_pages(src, out):
    """
    Write one page per package, their index and their navigation.

    @param src  the horus checkout.
    @param out  the folder of the generated pages.
    """
    rows, nav = [], ['nav:', '  - index.md']
    found = [p for p in packages(src) if (src / p[2] / 'README.md').is_file()]
    kept = {'index.md', *(f'{name}.md' for name, _, _ in found)}
    for page in [p for p in out.glob('*.md') if p.name not in kept]:
        page.unlink()  # of a package that is gone, or has another name
    for name, description, folder in found:
        write_if_changed(out / f'{name}.md', package_page(src, name, folder))
        rows.append(f'| [{name}]({name}.md) | {description} |')
        nav.append(f'  - {name}: {name}.md')
    index = (
        '# Packages\n\n'
        'Every package of the HORUS core, from its README in the horus repository.\n\n'
        '| Package | Description |\n|---|---|\n' + '\n'.join(rows) + '\n'
    )
    write_if_changed(out / 'index.md', index)
    write_if_changed(out / '.nav.yml', '\n'.join(nav) + '\n')


SECTIONS = {
    'msg': ('Message', 'Messages', ['Fields']),
    'srv': ('Service', 'Services', ['Request', 'Response']),
    'action': ('Action', 'Actions', ['Goal', 'Result', 'Feedback']),
}
DEFINITION = re.compile(r'^(?P<type>\S+)\s+(?P<name>[A-Za-z_]\w*)\s*(?P<rest>.*)$')


def cell(text):
    """
    Make text safe for a Markdown table cell.

    @param text  the text.
    @return the text with pipes escaped.
    """
    return text.replace('|', '\\|')


def parse_section(lines):
    """
    Read one section of an interface file (a message, or one part of a service or action).

    @param lines  the lines of the section.
    @return (description, constants, fields); constants are (type, name, value, comment), fields
            are (type, name, default, comment). Comment lines before a definition describe it,
            and so do comments at the end of its line.
    """
    description, pending, constants, fields = [], [], [], []
    for raw in lines:
        line = raw.strip()
        if line.startswith('#'):
            pending.append(line.lstrip('#').strip())
            continue
        if not line:
            if not constants and not fields:
                description += pending
                pending = []
            continue
        body, _, comment = line.partition('#')
        if not constants and not fields:
            description += pending
            pending = []
        text = ' '.join(pending + [comment.strip()]).strip()
        pending = []
        match = DEFINITION.match(body.strip())
        if not match:
            continue
        kind, name, rest = match['type'], match['name'], match['rest'].strip()
        if rest.startswith('='):
            constants.append((kind, name, rest[1:].strip(), text))
        else:
            fields.append((kind, name, rest, text))
    return ' '.join(d for d in description if d), constants, fields


def type_link(kind, package, known):
    """
    Show a field type, linked to its page when it is an interface of this site.

    @param kind     the type as written, e.g. Mark[] or human_msgs/Anthropometrics.
    @param package  the package of the interface that uses it.
    @param known    'package/Name' -> page path, relative to the interfaces folder.
    @return the Markdown for the table cell.
    """
    base = re.sub(r'(\[.*\]|<=\d+)$', '', kind)
    full = base if '/' in base else f'{package}/{base}'
    if full in known:
        return f'[`{cell(kind)}`](../../{known[full]})'
    return f'`{cell(kind)}`'


def missing_comments(path):
    """
    List what an interface file leaves undocumented: the file itself, or a constant or field.

    @param path  the interface file.
    @return one line per problem; empty when everything has a comment.
    """
    problems = []
    for index, part in enumerate(re.split(r'^---\s*$', path.read_text(), flags=re.M)):
        description, constants, fields = parse_section(part.splitlines())
        if index == 0 and not description:
            problems.append(f'{path}: no description comment at the top of the file')
        for _, name, *_, comment in constants + fields:
            if not comment:
                problems.append(f'{path}: "{name}" has no comment')
    return problems


def interface_page(path, package, kind, folder, known):
    """
    Write the page of one message, service or action.

    @param path     the interface file.
    @param package  its package.
    @param kind     msg, srv or action.
    @param folder   the package folder, relative to the horus checkout.
    @param known    'package/Name' -> page path, for linking field types.
    @return (page text, one-line description).
    """
    title, _, section_names = SECTIONS[kind]
    text = path.read_text()
    parts = re.split(r'^---\s*$', text, flags=re.M)
    out, summary = [], ''
    for index, part in enumerate(parts):
        description, constants, fields = parse_section(part.splitlines())
        if index == 0:
            summary = description
            out.append(f'{description}\n' if description else '')
        heading = section_names[index] if index < len(section_names) else f'Part {index + 1}'
        out.append(f'## {heading}\n')
        if index and description:
            out.append(f'{description}\n')
        if constants:
            out.append('| Constant | Type | Value | Description |\n|---|---|---|---|')
            out += [f'| `{n}` | `{t}` | `{cell(v)}` | {cell(c)} |' for t, n, v, c in constants]
            out.append('')
        if fields:
            default = any(d for _, _, d, _ in fields)
            head = '| Field | Type |' + (' Default |' if default else '') + ' Description |'
            out.append(head + '\n|---|---|' + ('---|' if default else '') + '---|')
            for t, n, d, c in fields:
                row = f'| `{n}` | {type_link(t, package, known)} |'
                row += f' `{cell(d)}` |' if default and d else (' |' if default else '')
                out.append(f'{row} {cell(c)} |')
            out.append('')
        if not constants and not fields:
            out.append('Empty.\n')
    rel = f'{folder.as_posix()}/{kind}/{path.name}'
    edit = f'{REPO_BLOB.replace("/blob/", "/edit/")}/{rel}'
    raw = '\n'.join('    ' + line for line in text.rstrip().splitlines())
    page = (
        f'---\nrender_macros: false\nedit_url: {edit}\n---\n\n# {path.stem}\n\n'
        f'**{title}** of `{package}` ([source]({REPO_BLOB}/{rel})).\n\n'
        + '\n'.join(out)
        + f'\n??? note "Definition"\n\n    ```\n{raw}\n    ```\n'
    )
    return page, summary.split('. ')[0].rstrip('.')


def field_types(path, package):
    """
    List the interface types an interface file uses in its fields.

    @param path     the interface file.
    @param package  its package.
    @return 'package/Name' for every field type that is not a primitive.
    """
    used = set()
    for part in re.split(r'^---\s*$', path.read_text(), flags=re.M):
        for kind, _, _, _ in parse_section(part.splitlines())[2]:
            base = re.sub(r'(\[.*\]|<=\d+)$', '', kind)
            if base[:1].isupper() or '/' in base:
                used.add(base if '/' in base else f'{package}/{base}')
    return used


def extras(example, users, known):
    """
    Write the Example and Used in sections of an interface page.

    @param example  the hand-written example (Markdown), or None.
    @param users    'package/Name' of the interfaces that contain this one.
    @param known    'package/Name' -> page path, relative to the interfaces folder.
    @return the Markdown of the two sections.
    """
    text = ''
    if users:
        links = ', '.join(f'[{u.split("/")[1]}](../../{known[u]})' for u in sorted(users))
        text += f'## Used in\n\nA part of {links}.\n\n'
    if example:
        text += f'## Example\n\n{example.strip()}\n\n'
    return text


def write_interface_pages(src, out, examples):
    """
    Write one page per message, service and action of the horus packages, and their index.

    Every interface needs a comment on every line, and an example in
    examples/interfaces/<package>/<Name>.md unless it is only a part of other interfaces (a message
    used as a field type), which get a Used in section instead. Anything missing fails the build.

    @param src       the horus checkout.
    @param out       the folder of the generated pages.
    @param examples  the folder of the hand-written examples.
    """
    files = []
    for name, _, folder in packages(src):
        for kind in SECTIONS:
            for path in sorted((src / folder / kind).glob(f'*.{kind}')):
                files.append((name, kind, folder, path))
    known = {f'{n}/{p.stem}': f'{n}/{k}/{p.stem}.md' for n, k, _, p in files}
    users = {key: set() for key in known}
    for name, _, _, path in files:
        for used in field_types(path, name):
            if used in users and used != f'{name}/{path.stem}':
                users[used].add(f'{name}/{path.stem}')
    problems = [line for _, _, _, path in files for line in missing_comments(path)]
    for name, _, _, path in files:
        example = examples / name / f'{path.stem}.md'
        if not users[f'{name}/{path.stem}'] and not example.is_file():
            problems.append(f'{path}: no example ({example})')
    if problems:
        raise ValueError('undocumented interfaces:\n  ' + '\n  '.join(problems))
    rows = {kind: [] for kind in SECTIONS}
    nav = ['nav:', '  - index.md']
    for name, kind, folder, path in files:
        page, summary = interface_page(path, name, kind, folder, known)
        example = examples / name / f'{path.stem}.md'
        more = extras(
            example.read_text() if example.is_file() else None, users[f'{name}/{path.stem}'], known
        )
        page = page.replace('\n??? note "Definition"', f'\n{more}??? note "Definition"', 1)
        write_if_changed(out / known[f'{name}/{path.stem}'], page)
        rows[kind].append(
            f'| [{path.stem}]({known[f"{name}/{path.stem}"]}) | `{name}` | ' f'{cell(summary)} |'
        )
    body = []
    for kind, (_, plural, _) in SECTIONS.items():
        if rows[kind]:
            body.append(f'## {plural}\n\n| Name | Package | Description |\n|---|---|---|')
            body += rows[kind] + ['']
            nav.append(f'  - {plural}:')
            nav += [
                f'    - {p.stem}: {known[f"{n}/{p.stem}"]}' for n, k, _, p in files if k == kind
            ]
    index = (
        '# Interfaces\n\nEvery message, service and action of the HORUS core, from the interface '
        'files and their comments.\n\n' + ('\n'.join(body) if body else 'No interface yet.\n')
    )
    write_if_changed(out / 'index.md', index)
    write_if_changed(out / '.nav.yml', '\n'.join(nav) + '\n')


def read_tag_file(tag_file):
    """
    Map every documented name of the tag file to its API page.

    @param tag_file  Doxygen's tag file.
    @return name -> page path relative to the API folder, with the anchor for members.
    """
    targets = {}
    for compound in ET.parse(tag_file).getroot().iter('compound'):
        name, page = compound.findtext('name'), compound.findtext('filename')
        if not page.endswith('.html'):
            page += '.html'
        targets[name] = page
        for member in compound.iter('member'):
            anchor_file = member.findtext('anchorfile')
            targets[f'{name}::{member.findtext("name")}'] = (
                f'{anchor_file}#{member.findtext("anchor")}'
            )
    return targets


def on_post_page_macros(env):
    """
    Send the edit button of a generated page to its source (the README in horus).

    MkDocs only; Zensical does not call this hook, and keeps the default edit link.

    @param env  the macros plugin environment, with the current page.
    """
    if env.page.meta.get('edit_url'):
        env.page.edit_url = env.page.meta['edit_url']


def define_env(env):
    """
    Generate the code pages and register the api() macro.

    @param env  the macros plugin environment.
    """
    project_dir = pathlib.Path(env.project_dir)
    docs_dir = pathlib.Path(env.conf['docs_dir'])
    src = find_horus(project_dir)
    tag_file = project_dir / 'macros' / 'cache' / 'horus.tag'
    run_doxygen(src, docs_dir / 'api', tag_file, docs_dir / 'assets' / 'logo_small.png')
    write_contract_page(src, docs_dir / 'configuration_and_development')
    write_package_pages(src, docs_dir / 'configuration_and_development' / 'packages')
    write_interface_pages(
        src,
        docs_dir / 'configuration_and_development' / 'interfaces',
        project_dir / 'examples' / 'interfaces',
    )
    targets = read_tag_file(tag_file)

    @env.macro
    def api(name, text=None):
        """
        Link to the API page of a class, namespace, file or member.

        @param name  the C++ name, e.g. 'horus_common::Executor'.
        @param text  the link text; the name by default.
        @return a Markdown link; an unknown name fails the build.
        """
        if name not in targets:
            raise KeyError(f'api(): no "{name}" in the HORUS C++ API')
        page_dir = os.path.dirname(env.page.file.src_uri)
        target = os.path.relpath(f'api/{targets[name]}', page_dir or '.')
        return f'[`{text or name}`]({target})'
