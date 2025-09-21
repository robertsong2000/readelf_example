# ELF Reader Demo

A C program that implements functionality similar to `readelf -l` to display ELF program headers and interpreter information.

## Features

- Reads ELF files (both 32-bit and 64-bit)
- Displays program headers with detailed information
- Shows program interpreter path (like `/lib/ld-linux-aarch64.so.1`)
- Formatted output similar to `readelf -l`
- Supports both Linux and macOS platforms

## Building

### Linux版本（默认）
```bash
make
# 或者
make linux
```

### macOS版本
```bash
make macos
```

## Usage

```bash
./generated/readelf_demo_linux <elf_file>
```

Example:
```bash
./generated/readelf_demo_linux /bin/ls
```

## 测试程序

生成测试ELF文件：
```bash
./generated/test_elf_linux
```

## Installation

To install system-wide:
```bash
sudo make install
```

## Clean

To remove the compiled binary:
```bash
make clean
```

## Dependencies

- Standard C library
- POSIX system calls (mmap, open, etc.)
- ELF header definitions (Linux系统自带)

## Output Example

```
ELF file: /bin/ls
Architecture: 64-bit

Program Headers:
  Type           Offset             VirtAddr           PhysAddr
                 FileSiz            MemSiz              Flags  Align
  ======================================================================  
  PHDR           0x0000000000000040 0x0000000000000040 0x0000000000000040
                 0x00000000000001f8 0x00000000000001f8  R      0x8
  INTERP         0x0000000000000238 0x0000000000000238 0x0000000000000238
                 0x000000000000001c 0x000000000000001c  R      0x1
      [Requesting program interpreter: /lib/ld-linux-aarch64.so.1]
  LOAD           0x0000000000000000 0x0000000000000000 0x0000000000000000
                 0x00000000000008c0 0x00000000000008c0  R      0x1000
  ...
```

## 文件说明

- `readelf_demo_linux.c` - Linux版本的ELF解析器主程序
- `readelf_demo.c` - macOS版本的ELF解析器主程序（包含自定义ELF定义）
- `test_elf_linux.c` - Linux版本的测试ELF文件生成器
- `test_elf.c` - macOS版本的测试ELF文件生成器

## License

This is a demonstration program for educational purposes.