#!/bin/python3
import re
import sys
import argparse
from pathlib import Path

TYPE_SYSTEMS = {
    'aliases': {
        'i8': 'i8', 'u8': 'u8',
        'i16': 'i16', 'u16': 'u16',
        'i32': 'i32', 'u32': 'u32',
        'i64': 'i64', 'u64': 'u64',
        'size': 'i64' if sys.maxsize > 2**32 else 'i32',
        'usize': 'u64' if sys.maxsize > 2**32 else 'u32'
    },
    'stdint': {
        'int8_t': 'int8_t', 'uint8_t': 'uint8_t',
        'int16_t': 'int16_t', 'uint16_t': 'uint16_t', 
        'int32_t': 'int32_t', 'uint32_t': 'uint32_t',
        'int64_t': 'int64_t', 'uint64_t': 'uint64_t'
    },
    'std': {
        'char': 'char', 'unsigned char': 'unsigned char',
        'short': 'short', 'unsigned short': 'unsigned short',
        'int': 'int', 'unsigned int': 'unsigned int',
        'long': 'long', 'unsigned long': 'unsigned long',
        'long long': 'long long', 'unsigned long long': 'unsigned long long'
    }
}

CONVERSION_TABLES = {
    ('aliases', 'stdint'): {
        'i8': 'int8_t', 'u8': 'uint8_t',
        'i16': 'int16_t', 'u16': 'uint16_t',
        'i32': 'int32_t', 'u32': 'uint32_t',
        'i64': 'int64_t', 'u64': 'uint64_t'
    },
    ('aliases', 'std'): {
        'i8': 'char', 'u8': 'unsigned char',
        'i16': 'short', 'u16': 'unsigned short',
        'i32': 'int', 'u32': 'unsigned int',
        'i64': 'long long', 'u64': 'unsigned long long'
    },
    ('std', 'stdint'): {
        'char': 'int8_t', 'unsigned char': 'uint8_t',
        'short': 'int16_t', 'unsigned short': 'uint16_t',
        'int': 'int32_t', 'unsigned int': 'uint32_t',
        'long': 'int64_t' if sys.maxsize > 2**32 else 'int32_t',
        'unsigned long': 'uint64_t' if sys.maxsize > 2**32 else 'uint32_t',
        'long long': 'int64_t', 'unsigned long long': 'uint64_t'
    }
}

CONVERSION_TABLES.update({
    ('stdint', 'aliases'): {v: k for k, v in CONVERSION_TABLES[('aliases', 'stdint')].items()},
    ('std', 'aliases'): {v: k for k, v in CONVERSION_TABLES[('aliases', 'std')].items()},
    ('stdint', 'std'): {
        'int8_t': 'char', 'uint8_t': 'unsigned char',
        'int16_t': 'short', 'uint16_t': 'unsigned short',
        'int32_t': 'int', 'uint32_t': 'unsigned int',
        'int64_t': 'long long', 'uint64_t': 'unsigned long long'
    }
})

def detect_source_format(content):
    if re.search(r'\b(u?int\d{1,2}_t\b)', content):
        return 'stdint'
    elif re.search(r'\b(unsigned\s+\w+|long\s+long)\b', content):
        return 'std'
    return 'aliases'

def convert_types(content, source, target):
    if source == target:
        return content
    
    table = CONVERSION_TABLES.get((source, target))
    if not table:
        temp = convert_types(content, source, 'aliases')
        return convert_types(temp, 'aliases', target)
    
    pattern = re.compile(r'\b(' + '|'.join(map(re.escape, table)) + r')\b')
    return pattern.sub(lambda m: table[m.group(0)], content)

def process_file(input_file, output_file, target_format):
    content = Path(input_file).read_text()
    source_format = detect_source_format(content)
    converted = convert_types(content, source_format, target_format)
    Path(output_file).write_text(converted)

def main():
    parser = argparse.ArgumentParser(
        description='Type System Converter - Convert between C type notations',
        formatter_class=argparse.ArgumentDefaultsHelpFormatter)
    
    parser.add_argument('file', help='Source file to process')
    
    conv_group = parser.add_mutually_exclusive_group(required=True)
    conv_group.add_argument('--to-aliases', action='store_true', 
                          help='Convert to short aliases (i8, u32)')
    conv_group.add_argument('--to-stdint', action='store_true',
                          help='Convert to stdint.h types (int8_t, uint32_t)')
    conv_group.add_argument('--to-std', action='store_true',
                          help='Convert to standard C types')
    
    parser.add_argument('-i', '--in-place', action='store_true',
                      help='Modify file directly instead of creating new file')
    parser.add_argument('-v', '--verbose', action='store_true',
                      help='Show detailed conversion info')
    
    args = parser.parse_args()
    
    target_format = 'aliases' if args.to_aliases else \
                   'stdint' if args.to_stdint else 'std'
    
    try:
        if args.in_place:
            temp_file = f"{args.file}.tmp"
            process_file(args.file, temp_file, target_format)
            Path(temp_file).replace(args.file)
            if args.verbose:
                print(f"Converted {args.file} in-place to {target_format} notation")
        else:
            suffix = '_aliases' if args.to_aliases else \
                    '_stdint' if args.to_stdint else '_std'
            output_file = f"{Path(args.file).stem}{suffix}{Path(args.file).suffix}"
            process_file(args.file, output_file, target_format)
            if args.verbose:
                src_format = detect_source_format(Path(args.file).read_text())
                print(f"Converted from {src_format} to {target_format} in {output_file}")
        
    except Exception as e:
        print(f"Error: {str(e)}", file=sys.stderr)
        sys.exit(1)

if __name__ == '__main__':
    main()
