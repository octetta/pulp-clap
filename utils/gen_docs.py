#!/usr/bin/env python3
import re
import sys
import os

def generate_docs(input_file, output_file):
    with open(input_file, 'r') as f:
        content = f.read()

    # Find all @doc(name) blocks
    blocks = re.finditer(r'@doc\((.*?)\)\n(.*?)\n\s*@enddoc', content, re.DOTALL)
    
    docs = {}
    
    for match in blocks:
        key = match.group(1).strip()
        body = match.group(2).strip()
        
        # Parse YAML-like body
        entry = {'key': key, 'body': body, 'description': ''}
        for line in body.split('\n'):
            line = line.strip()
            if ':' in line:
                k, v = line.split(':', 1)
                entry[k.strip().lower()] = v.strip()
                
        # Only care about commands for now
        if key.startswith('command.'):
            cmd = key.replace('command.', '')
            cat = entry.get('category', 'misc')
            
            if cat not in docs:
                docs[cat] = []
            docs[cat].append(entry)

    # Find standalone @doc blocks (long descriptions)
    # We'll map them heuristically by looking for `cmd` at the start
    long_docs = re.finditer(r'@doc\n(.*?)\n\s*@enddoc', content, re.DOTALL)
    long_doc_map = {}
    for match in long_docs:
        body = match.group(1).strip()
        first_line = body.split('\n')[0].strip()
        if first_line.startswith('`') and '`' in first_line[1:]:
            cmd = first_line.split('`')[1]
            long_doc_map[cmd] = body

    with open(output_file, 'w') as f:
        f.write('# Skred/Pulp Scripting Reference\n\n')
        f.write('This document lists all available commands for `.skred` files loaded via CLAP plugin state.\n\n')
        
        for cat in sorted(docs.keys()):
            f.write(f'## Category: {cat.title()}\n\n')
            for entry in sorted(docs[cat], key=lambda x: x.get('name', '')):
                name = entry.get('name', entry['key'])
                summary = entry.get('summary', '')
                
                f.write(f'### `{name}`\n\n')
                if summary:
                    f.write(f'**Summary**: {summary}\n\n')
                    
                if name in long_doc_map:
                    f.write(f'{long_doc_map[name]}\n\n')
                
                f.write('---\n\n')

if __name__ == '__main__':
    if len(sys.argv) < 3:
        print("Usage: gen_docs.py <skode.c.kit> <output.md>")
        sys.exit(1)
    generate_docs(sys.argv[1], sys.argv[2])
