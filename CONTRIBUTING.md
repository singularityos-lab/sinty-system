# Contributing to sinty-tpm

Thanks for your interest in contributing!

## Quick Start

```bash
git clone https://github.com/singularityos-lab/sinty-tpm
cd sinty-tpm
foundation check .
foundation test .
foundationc lint .
```

The tests run a stand-in for `sintykey-tpm` from `testdata`; no TPM is needed.

## Guidelines

- Keep changes additive and tested. The Key daemon and the Core daemon both reach the TPM
  through this package.
- Follow the [Foundation Code Standard](https://github.com/mirkobrombin/foundation-lang/blob/v1.0.0/docs/foundation-code-standard.md);
  `foundationc lint .` must report nothing.
- Match the surrounding style. Comments explain WHY, not WHAT.
- By submitting a contribution you agree to the [CLA](CLA.md).

## License

MIT OR Apache-2.0.
