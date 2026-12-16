"""Builds both PDFs in docs/.

1. Runs Doxygen on the headers and compiles the API reference (docs/latex).
2. Reads each documented symbol's name, signature and brief from the
   Doxygen XML output (docs/xml), and its anchor and page from the API
   reference, and writes them to docs/design/apilinks.tex.
3. Compiles the design document, which links into the API reference.

Run from anywhere:  python docs/build_docs.py
"""

import os
import re
import shutil
import subprocess
import xml.etree.ElementTree as ET

DOCS = os.path.dirname(os.path.abspath(__file__))
ROOT = os.path.dirname(DOCS)
LATEX = os.path.join(DOCS, 'latex')
XML = os.path.join(DOCS, 'xml')
DESIGN = os.path.join(DOCS, 'design')

API_PDF = 'api_reference.pdf'
DESIGN_PDF = 'automata_design.pdf'

# Member kinds that get an entry. Typedefs and enums are left out of the
# design document's links; the API reference still lists them.
KINDS = {'function', 'define', 'enum'}


def run(cmd, cwd):
    print('>> ' + ' '.join(cmd))
    subprocess.run(cmd, cwd=cwd, check=True,
                   stdout=subprocess.DEVNULL, stderr=subprocess.DEVNULL)


def pdflatex(tex, cwd, passes=2):
    for _ in range(passes):
        # pdflatex exits non-zero on warnings in batch mode; check the PDF instead.
        subprocess.run(['pdflatex', '-interaction=nonstopmode', tex], cwd=cwd,
                       stdout=subprocess.DEVNULL, stderr=subprocess.DEVNULL)
    pdf = os.path.join(cwd, tex.replace('.tex', '.pdf'))
    with open(os.path.join(cwd, tex.replace('.tex', '.log')), errors='replace') as f:
        errors = [line for line in f if line.startswith('!')]
    if errors or not os.path.exists(pdf):
        raise SystemExit('pdflatex failed on %s:\n  %s' % (tex, '  '.join(errors[:5])))
    return pdf


def tex_escape(s):
    """Escapes plain text from the XML for use in LaTeX (T1 encoding, so
    < > | print as themselves; << and >> are split so they don't become
    guillemets)."""
    out = []
    for ch in ' '.join(s.split()):
        if ch in '<>':
            out.append(ch + '{}')
        elif ch in '&%$#_{}':
            out.append('\\' + ch)
        elif ch == '\\':
            out.append('\\textbackslash{}')
        elif ch == '~':
            out.append('\\textasciitilde{}')
        elif ch == '^':
            out.append('\\textasciicircum{}')
        else:
            out.append(ch)
    return ''.join(out)


def text(node):
    return '' if node is None else ' '.join(''.join(node.itertext()).split())


def first_sentence(s):
    m = re.match(r'(.*?[.!?])(\s|$)', s)
    return m.group(1) if m else s


def brief_of(member, section):
    """The member's brief. Falls back to the first sentence of its detailed
    description, then to its @name group's description (STL_util.h documents
    each group of overloads once)."""
    return (text(member.find('briefdescription'))
            or first_sentence(text(member.find('detaileddescription')))
            or first_sentence(text(section.find('description'))))


def members(cdef):
    """(memberdef, sectiondef) for every member that gets an entry. Names
    ending in _ are internal helpers and are skipped."""
    for sec in cdef.findall('sectiondef'):
        for m in sec.findall('memberdef'):
            if (m.get('kind') in KINDS and brief_of(m, sec)
                    and not text(m.find('name')).endswith('_')):
                yield m, sec


def label(xml_id):
    """XML ids are <compound>_1<anchor>; LaTeX labels are <compound>_<anchor>."""
    head, sep, anchor = xml_id.rpartition('_1')
    return head + '_' + anchor if sep and re.fullmatch(r'a[0-9a-f]{32}', anchor) else xml_id


def compounds():
    """(kind, compounddef) for every class, struct, header and namespace."""
    index = ET.parse(os.path.join(XML, 'index.xml')).getroot()
    for comp in index.findall('compound'):
        if comp.get('kind') in ('class', 'struct', 'file', 'namespace'):
            root = ET.parse(os.path.join(XML, comp.get('refid') + '.xml')).getroot()
            yield comp.get('kind'), root.find('compounddef')


def clashing_names():
    """Free-function names documented in more than one header (to_NFA,
    operator<<). Those get the header as a suffix: to_NFA@Regex."""
    seen = {}
    for kind, cdef in compounds():
        if kind == 'file':
            for m, _ in members(cdef):
                seen.setdefault(text(m.find('name')), set()).add(text(cdef.find('compoundname')))
    return {name for name, files in seen.items() if len(files) > 1}


def extract_api():
    with open(os.path.join(LATEX, 'refman.aux')) as f:
        pages = dict(re.findall(r'\\newlabel\{(\w+)\}\{\{[^}]*\}\{(\d+)\}', f.read()))

    clashes = clashing_names()
    entries = {}

    def add(key, xml_id, display, sig, brief):
        # Overloads in the same scope share a key; the first one gets the link.
        if key in entries or not brief:
            return
        lbl = label(xml_id)
        entries[key] = (key, lbl, pages.get(lbl, '?'), tex_escape(sig),
                        tex_escape(brief), tex_escape(display))

    for kind, cdef in compounds():
        cname = text(cdef.find('compoundname'))
        if kind in ('class', 'struct'):
            add(cname, cdef.get('id'), cname, '', text(cdef.find('briefdescription')))
        for m, sec in members(cdef):
            name = text(m.find('name'))
            is_fn = m.get('kind') == 'function'
            if kind == 'file':
                key = name + ('@' + os.path.splitext(cname)[0] if name in clashes else '')
                display = name
            else:
                key = display = cname + '::' + name
            if is_fn and not name.startswith('operator'):
                display += '()'
            add(key, m.get('id'), display,
                text(m.find('argsstring')) if is_fn else '', brief_of(m, sec))

    out = os.path.join(DESIGN, 'apilinks.tex')
    with open(out, 'w') as f:
        f.write('% Generated by build_docs.py from the Doxygen output. Do not edit.\n')
        for e in entries.values():
            f.write('\\apientry{%s}{%s}{%s}{%s}{%s}{%s}\n' % e)
    print('   %d API entries -> %s' % (len(entries), out))


def main():
    run(['doxygen', 'Doxyfile'], ROOT)
    shutil.copy(pdflatex('refman.tex', LATEX), os.path.join(DOCS, API_PDF))
    extract_api()
    shutil.copy(pdflatex('automata_design.tex', DESIGN, passes=3),
                os.path.join(DOCS, DESIGN_PDF))
    print('Done: docs/%s and docs/%s' % (DESIGN_PDF, API_PDF))


if __name__ == '__main__':
    main()
