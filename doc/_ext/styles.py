#  Copyright (c) 2025 Tobias Erbsland - https://erbsland.dev
#  SPDX-License-Identifier: Apache-2.0

import re

from docutils import nodes

RE_PARAM_IN_TEXT = re.compile(R"^(.*?)<([^<>]+)>(.*?)$")
RE_PARAM_PATTERN = re.compile(R"<([^<>]+?)>")


def esc_code(name, rawtext, text, lineno, inliner, options=None, content=None):
    match = RE_PARAM_IN_TEXT.match(text)
    if match:
        prefix = match.group(1)
        parameter = match.group(2)
        suffix = match.group(3)
        result_nodes = []
        if prefix:
            result_nodes.append(nodes.inline(text=f'\\{prefix}', classes=['esc-expression']))
        else:
            result_nodes.append(nodes.inline(text=f'\\', classes=['esc-expression']))
        result_nodes.append(nodes.emphasis(text=f'{parameter}', classes=['esc-parameter']))
        if suffix:
            result_nodes.append(nodes.inline(text=f'{suffix}', classes=['esc-expression']))
    else:
        result_nodes = [nodes.inline(text=f'\\{text}', classes=['esc-expression'])]
    return result_nodes, []

def expression(name, rawtext, text, lineno, inliner, options=None, content=None):
    result_nodes = []
    last_end = 0

    for match in RE_PARAM_PATTERN.finditer(text):
        # Add text before the parameter
        if match.start() > last_end:
            result_nodes.append(nodes.inline(text=text[last_end:match.start()], classes=['esc-expression']))

        # Add the parameter
        result_nodes.append(nodes.emphasis(text=match.group(1), classes=['esc-parameter']))
        last_end = match.end()

    # Add remaining text after the last parameter
    if last_end < len(text):
        result_nodes.append(nodes.inline(text=text[last_end:], classes=['esc-expression']))

    # If no parameters were found, treat entire text as expression
    if not result_nodes:
        result_nodes = [nodes.inline(text=text, classes=['esc-expression'])]

    return result_nodes, []

def unicode(name, rawtext, text, lineno, inliner, options=None, content=None):
    code = int(text, 16)
    return [nodes.inline(text=f'U+{code:04X}', classes=['unicode-codepoint'])], []


def setup(app):
    app.add_role("esc_code", esc_code)
    app.add_role("expression", expression)
    app.add_role("unicode", unicode)
    return {
        "version": "1.0",
        "parallel_read_safe": True,
        "parallel_write_safe": True,
    }
