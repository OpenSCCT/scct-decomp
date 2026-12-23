# Splinter Cell: Chaos Theory decompilation

This project is rebuilding the source code of *Splinter Cell: Chaos Theory* (2005) by working backwards from the finished game.

> [!IMPORTANT]
> ### Progress so far
>
> | | Matched | Cleaned up |
> | --- | --- | --- |
> | **Versus** (Spies vs Mercs) | [![Versus matched](https://img.shields.io/badge/dynamic/regex?url=https%3A%2F%2Fraw.githubusercontent.com%2FOpenSCCT%2Fscct-decomp%2Fmain%2Freports%2Fprogress.json&search=%22steam-252084-versus%22%5B%5Cs%5CS%5D%2A%3F%22percent%22%3A%20%28%5Cd%2B%28%3F%3A%5C.%5Cd%7B1%2C2%7D%29%3F%29&replace=%241%25&label=&color=2ea44f&style=for-the-badge&cacheSeconds=300)](reports/progress.json) | [![Versus cleaned up](https://img.shields.io/badge/dynamic/regex?url=https%3A%2F%2Fraw.githubusercontent.com%2FOpenSCCT%2Fscct-decomp%2Fmain%2Freports%2Frules.json&search=%22steam-252084-versus%22%5B%5Cs%5CS%5D%2A%3F%22verified_under_rules%22%3A%20%5C%7B%22functions%22%3A%20%5Cd%2B%2C%20%22bytes%22%3A%20%28%5Cd%2B%29%5Cd%7B3%7D%5C%7D&replace=%241%20KB%20of%202%2C850%20KB&label=&color=1f6feb&style=flat-square&cacheSeconds=300)](reports/rules.json) |
> | **Campaign and co-op** | [![Campaign matched](https://img.shields.io/badge/dynamic/regex?url=https%3A%2F%2Fraw.githubusercontent.com%2FOpenSCCT%2Fscct-decomp%2Fmain%2Freports%2Fprogress.json&search=%22steam-252084-campaign%22%5B%5Cs%5CS%5D%2A%3F%22percent%22%3A%20%28%5Cd%2B%28%3F%3A%5C.%5Cd%7B1%2C2%7D%29%3F%29&replace=%241%25&label=&color=2ea44f&style=for-the-badge&cacheSeconds=300)](reports/progress.json) | [![Campaign cleaned up](https://img.shields.io/badge/dynamic/regex?url=https%3A%2F%2Fraw.githubusercontent.com%2FOpenSCCT%2Fscct-decomp%2Fmain%2Freports%2Frules.json&search=%22steam-252084-campaign%22%5B%5Cs%5CS%5D%2A%3F%22verified_under_rules%22%3A%20%5C%7B%22functions%22%3A%20%5Cd%2B%2C%20%22bytes%22%3A%20%28%5Cd%2B%29%5Cd%7B3%7D%5C%7D&replace=%241%20KB%20of%208%2C083%20KB&label=&color=1f6feb&style=flat-square&cacheSeconds=300)](reports/rules.json) |
>
> **Matched** code rebuilds into exactly the same bytes as the original game.
> **Cleaned up** code also passes the project's checks for proper, readable source code.
> The Versus total leaves out the filler bytes between functions, because they aren't code. It also leaves out [112 routines](pc/assembly_maps/steam-252084-versus.tsv) that were originally written in assembly. In 26 of them a few lines of C++ may surround the assembly.
> It leaves out [48 functions of Microsoft's D3DX8 maths library](pc/library_maps/steam-252084-versus.tsv) too, about 10 KB. Microsoft built those with old Intel compilers that we can't find a clean copy of, so we can't rebuild them.
> Leaving them out on 23 December 2026 moved the matched figure from 99.27% to 99.62% without any new matches. Leaving out the last 26 assembly routines that day added another 0.15 points. The 48 functions go back in if the compilers turn up. The library's other compiled code stays in the total. All of it matches.
>
> These numbers update by themselves. The [ByteMatch page](https://bytematch.dev/OpenSCCT/scct-decomp) shows the matched figures too. Its "fully linked" figure is 0% because nobody has joined the rebuilt code into a whole game program yet.

## What is this?

The game shipped as a program that computers can run but people can't easily read. The original source code was never officially released.
Contributors study that program one small piece at a time and write new C and C++ code that does the same job.
When the new version builds into the same bytes as the original, that piece is right.

With readable source code, people can understand how the game works, fix its bugs and keep it running on modern computers.

## Can I play it?

Not yet. This is a work in progress, and it doesn't build into a playable game.
There are no game files here. You need your own copy of the game to work on the project.

Looking for the wider project? Visit the [OpenSCCT hub](https://github.com/OpenSCCT/OpenSCCT).

## Which versions?

- **PC (Steam):** the main focus. [PC guide](pc/README.md)
- **PlayStation 2 (European version):** early research. [PlayStation 2 guide](ps2/README.md)

## Want to help?

Start with the [PC guide](pc/README.md) to set up your tools, then read the [project guide](AGENTS.md) and [code rules](docs/code-rules/README.md).

Only submit original code. Never upload game files or use leaked source code. [Full rules](https://github.com/OpenSCCT/OpenSCCT/blob/main/re/PROVENANCE.md)
