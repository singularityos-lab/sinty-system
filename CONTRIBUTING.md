# Contributing to sinty-recovery-code

Thanks for your interest in contributing!

## Quick Start

```bash
git clone https://github.com/singularityos-lab/sinty-recovery-code
cd sinty-recovery-code
foundation check .
foundation test .
foundationc lint .
```

`libsinty-recovery-code-core` and its header `sinty-recovery-code/v1.h` from
[libsingularity](https://github.com/singularityos-lab/libsingularity) must be installed to build
and test.

## Guidelines

- Keep changes additive and tested. A code written by one Sinty program must be read back
  by every other one, so the alphabet and the grouping never change; prefer small, verifiable commits over large rewrites.
- Follow the [Foundation Code Standard](https://github.com/mirkobrombin/foundation-lang/blob/v1.0.0/docs/foundation-code-standard.md);
  `foundationc lint .` must report nothing.
- Match the surrounding style. Comments explain WHY, not WHAT.
- By submitting a contribution you agree to the [CLA](CLA.md).

## License

MIT OR Apache-2.0.
