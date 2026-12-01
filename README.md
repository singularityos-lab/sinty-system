# recoverycode

Recovery codes for Sinty programs: what a person writes down to get back a
key when every other way in is gone. A code is 16 random bytes in Crockford
base32, read in groups of five, such as `MPJTB-9D5MP-JTB9D-5MPJT-B9D5M`.

- `New` makes a code from the random source of the system.
- `Of` writes given bytes as a code.
- `Normalize` turns what a person typed into the bytes a key is derived
  from: case, spaces and dashes do not matter, and O, I and L are read as
  0, 1 and 1.

## Use

```
dependency recoverycode ^0.1.0 registry foundation
```

```foundation
import recoverycode

fn secretOf(typed String) own std.bytes.Bytes {
    recoverycode.Normalize(typed)
}
```

## License

MIT OR Apache-2.0.
