# Contributing to sinty-system

Thanks for your interest in contributing!

## Quick Start

```bash
git clone https://github.com/singularityos-lab/sinty-system
cd sinty-system
foundationc package check . --target linux
foundationc test . --backend c
foundationc lint .
```

`libsinty-system-core` from
[libsingularity](https://github.com/singularityos-lab/libsingularity) must be installed to link
and run the tests. The clock records in `src/clock.fn` follow its `sinty-system/v1.h` ABI.

## Guidelines

- Keep changes additive and tested. Every Sinty program that asks the system through this
  package sees what it returns; prefer small, verifiable commits over large rewrites.
- Follow the [Foundation Code Standard](https://github.com/mirkobrombin/foundation-lang/blob/v1.2.0/docs/foundation-code-standard.md);
  `foundationc lint .` must report nothing.
- Match the surrounding style. Comments explain WHY, not WHAT.
- By submitting a contribution you agree to the [CLA](CLA.md).

## License

MIT OR Apache-2.0.
