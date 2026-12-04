# sintysystem

The Sinty system library: the clock chip, the state of the system clock, the services of the
machine, the kind of network the device is on, its TPM and recovery codes.

- `ClockSynchronized` tells whether the kernel holds the clock to follow a time source.
- `ReadChip` and `WriteChip` read and set the clock chip.
- `ServiceState` and `ControlService` ask the service manager about a unit and tell it what to do
  with one.
- `ReadNetworkKind` and `NetworkMetered` read what the network manager wrote into `NetworkDir()`,
  and `WriteNetworkKind` stores it, replacing the kind at once. A kind that is not known reads as
  public.
- `Admitted` lets a peer in unless the device is on a public network and the peer is not on a
  cable, a USB network link. Until the manager has written anything every peer is let in, so
  recovery and early boot keep their way in. `AdmitLocal` decides on a connection by the local
  address it reached, `AdmitPeer` on a datagram by the network that holds its sender.
- `TPM` is what a program asks of the TPM: the endorsement key fingerprint, sealing a key to a
  PIN, monotonic counters and P-256 signing keys. `HelperTPM` reaches it through the
  `/usr/libexec/sintykey-tpm` helper, handing it input and taking its output through files in a
  private scratch directory that is overwritten with zeros and removed after each call. A missing
  helper reads as `TPMError.Unavailable`, exit status 1 from `unseal` as `WrongPIN`, 75 from
  `sign` as `LockedOut`. `Unbound` runs the helper without `SINTYKEY_SEAL_PCRS`, so a sealed key
  does not depend on the boot measurements; `Detailed` words every failure as
  `unseal: exit status 1: <output>`. `NoTPM` stands for a device without one, `FakeTPM` for one
  made of software in tests.
- A recovery code is what a person writes down to get back a key when every other way in is
  gone: 16 random bytes in Crockford base32, read in groups of five, such as
  `MPJTB-9D5MP-JTB9D-5MPJT-B9D5M`. `NewRecoveryCode` makes one from the random source of the
  system, `RecoveryCodeOf` writes given bytes as a code, and `NormalizeRecoveryCode` turns what a
  person typed into the bytes a key is derived from: case, spaces and dashes do not matter, and
  O, I and L are read as 0, 1 and 1.

The clock and service calls bind directly to the C ABI of `libsinty-system-core`, which ships
with [libsingularity](https://github.com/singularityos-lab/libsingularity). Install the shared
library before linking applications that use this package. The package source and its tests
live in `src/` and `tests/`.

## Use

Use Foundation 1.2.0 or later within the 1.x series. Network policy, TPM access and recovery codes
are part of this package. The standalone package versions remain available for existing lockfiles.

```
dependency sintysystem ^0.2.1 registry foundation
```

```foundation
import sintysystem

fn timeServiceRuns() bool {
    const state = sintysystem.ServiceState("chrony.service") else {
        return false
    }
    state == "active"
}
```

## License

MIT OR Apache-2.0.
