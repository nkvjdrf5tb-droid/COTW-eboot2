# CUSA08661 v2.11 player-stat offsets

Verified against the supplied EBOOT SHA-256:

`9458bfd028032daad7939c024908321e7120359cf9231a0fea2c5a476c997eb2`

The executable uses a global pointer stored at image-relative address `0x02efbb50`. The object it points to has a readiness byte at `+0xec10`. The player-stat view uses the subobject at `+0x368`.

| Field | Image-relative address from object | Offset from `object + 0x368` | Evidence |
|---|---:|---:|---|
| Experience | `+0x378` | `+0x10` | `m_Experience` reference in function `0x01e60cb0` |
| Money / cash available | `+0x408` | `+0xa0` | `m_Money` in `0x01e60cb0`; `m_CashAvailable` in `0x01eae1a0` |
| Skill points | `+0x37c` | `+0x14` | `m_SkillPoints` reference in `0x01e60cb0` |
| Perk points | `+0x380` | `+0x18` | `m_PerkPoints` reference in `0x01e60cb0` |
| Level | `+0x374` | `+0x0c` | `m_Level` reference in `0x01e60cb0` |

These are 32-bit values in the inspected code. The plugin must continue to check the title ID, game version, object pointer, readiness byte, and plausible current values before writing. Static references verify the field mapping, but they do not replace an in-game test.
