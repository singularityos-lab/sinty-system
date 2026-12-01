# netkind

What kind of network a Sinty device is on, for Foundation programs. The
network manager writes it; the firewall, the debug bridge, Nearby and
updates decide on it.

- `Read` and `Metered` read what the manager wrote into `Dir()`, and
  `Write` stores it, replacing the kind at once. A kind that is not
  known reads as public.
- `Admitted` lets a peer in unless the device is on a public network and
  the peer is not on a cable, a USB network link. Until the manager has
  written anything every peer is let in, so recovery and early boot keep
  their way in.
- `AdmitLocal` decides on a connection by the local address it reached,
  `AdmitPeer` on a datagram by the network that holds its sender.

## Use

```
dependency netkind ^0.1.0 registry foundation
```

```foundation
import netkind

fn welcome(local String) bool {
    netkind.AdmitLocal(netkind.Dir(), local)
}
```

## License

MIT OR Apache-2.0.
