# Huffman compression in C++

A lossless file compressor and decompressor built on Huffman coding, written from scratch in C++ with no libraries beyond the standard streams. It works on any binary file: images, video, text.

## How it works

1. **Count byte frequencies** in a single pass over the file into a 256-entry array (O(N)).
2. **Build the Huffman tree** from a frequency-ordered linked list: repeatedly take the two least frequent nodes, join them under a new parent and insert it back in order.
3. **Generate codes** by walking the tree (left = `0`, right = `1`) into a 256-entry code table.
4. **Pack the bitstream** into bytes, padding the last byte; the exact bit count is saved so padding is never decoded.
5. **Decompress** by rebuilding the same tree from the saved frequencies and walking it bit by bit.

## Results

Measured with the phase 3 program; every file was restored byte for byte (checked with `cmp`).

| File | Original | Compressed | Size |
| --- | ---: | ---: | ---: |
| `test2.bmp` | 120,054 B | 20,013 B | 16.7% |
| `Phase 3.cpp` (source text) | 7,608 B | 4,202 B | 55.2% |
| `sample.bmp` (photo) | 818,058 B | 806,037 B | 98.5% |

Images with large flat areas compress well; photos are already close to random at the byte level, so Huffman coding alone gains little. Compressed sizes exclude the small `metadata.txt` file (about 2 KB at most).

## Repository layout

| Folder | What it is |
| --- | --- |
| `Huffman Compress/` | Phase 1: builds the tree from a letter-frequency list and packs a bit string into bytes |
| `Huffman decompress/` | Phase 2: rebuilds the tree from a frequency list and decodes |
| `Huffman phase 3 (vid, img, file)/` | Phase 3: one program that compresses and restores any file |

## Build and run (phase 3)

Visual Studio: open `Huffman phase 3 (vid, img, file)/Huffman phase 3.slnx` and run.

Any other platform with g++:

```sh
g++ -O2 -std=c++17 -o huff "Huffman phase 3 (vid, img, file)/Huffman phase 3/Phase 3.cpp"
./huff          # enter c, then a file name such as sample.bmp
./huff          # enter d, then Compressed.txt
```

Compressing writes three files next to the program:

- `Compressed.txt`: the packed bitstream
- `metadata.txt`: byte frequencies and the exact bit count
- `extention.txt`: the original extension

Decompressing reads them and writes `restored.<ext>`.

## What I worked on

- Cut the frequency-analysis step from O(N²) to O(N) with a direct 256-entry count array.
- Packed variable-length codes into bytes with bit-perfect round trips.
- Fixed memory leaks in tree cleanup with a post-order delete.
