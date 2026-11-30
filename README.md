# sintysystem

The Sinty system library for Foundation programs: the clock chip, the state of the system clock
and the services of the machine, through the same C interface every other Sinty program uses.

- `ClockSynchronized` tells whether the kernel holds the clock to follow a time source.
- `ReadChip` and `WriteChip` read and set the clock chip.
- `ServiceState` and `ControlService` ask the service manager about a unit and tell it what to do
  with one.

It links `libsinty-system-core`, which ships with
[libsingularity](https://github.com/singularityos-lab/libsingularity); the library and its header
`sinty-system/v1.h` must be installed where the program is built.

## Use

```
dependency sintysystem ^0.1.0 registry foundation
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
