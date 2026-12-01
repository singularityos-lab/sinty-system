# Contributing to sinty-netkind

Thanks for your interest in contributing!

## Quick Start

```bash
git clone https://github.com/singularityos-lab/sinty-netkind
cd sinty-netkind
foundation check .
foundation test .
foundationc lint .
```

`libsinty-netkind-core` and its header `sinty-netkind/v1.h` from
[libsingularity](https://github.com/singularityos-lab/libsingularity) must be installed to build
and test.

## Guidelines

- Keep changes additive and tested. The network manager writes what this package reads, and
  the firewall, the debug bridge, Nearby and updates decide on it.
- Follow the [Foundation Code Standard](https://github.com/mirkobrombin/foundation-lang/blob/v1.0.0/docs/foundation-code-standard.md);
  `foundationc lint .` must report nothing.
- Match the surrounding style. Comments explain WHY, not WHAT.
- By submitting a contribution you agree to the [CLA](CLA.md).

## License

MIT OR Apache-2.0.
