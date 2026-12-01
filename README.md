# sintytpm

The TPM of a Sinty device, for Foundation programs, reached through the `sintykey-tpm` helper.

- `TPM` is what a program asks of it: the endorsement key fingerprint, sealing a key to a PIN,
  monotonic counters and P-256 signing keys.
- `HelperTPM` runs `/usr/libexec/sintykey-tpm`, handing it input and taking its output through
  files in a private scratch directory that is overwritten with zeros and removed after each
  call. A missing helper reads as `TPMError.Unavailable`, exit status 1 from `unseal` as
  `WrongPIN`, 75 from `sign` as `LockedOut`.
- `Unbound` runs the helper without `SINTYKEY_SEAL_PCRS`, so a sealed key does not depend on
  the boot measurements. `Detailed` words every failure, a wrong PIN and a lockout too, as
  `unseal: exit status 1: <output>`.
- `NoTPM` stands for a device without one, `FakeTPM` for one made of software in tests.

## Use

```
dependency sintytpm ^0.1.0 registry foundation
```

```foundation
import sintytpm
import std.bytes

fn seal(seed bytes.Bytes) Result<own sintytpm.Sealed, sintytpm.TPMError> {
    var tpm = sintytpm.NewHelperTPM("/run/sinty-core/tpm")
    tpm.Unbound = true
    tpm.Seal(seed, "")
}
```

## License

MIT OR Apache-2.0.
