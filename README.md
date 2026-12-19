### It's not a full library, for now it only has 2 functions I'll be adding more soon
# EzCLI
### A very lightweight, single-header library written in C and compatibile with C++.
## Documentation
### What are **NODISCARD**, **PURE**, **BOOL**, **TRUE** and **FALSE** on diffrent standards
| Standard | ANSI C | C99 | C23 | C++98 | C++20 | GNU | other |
| :--- | :---: | :--: | :---: | :---: | :---: | :---: | ---: |
| NODISCARD | | | `[[nodiscard]]` | | `[[nodiscard]]` | `__attribute__((warn_unused_result))` | |
| PURE | | | | | | `__attribute__((pure))` | |
| BOOL | `int` | `_Bool` | `bool` | `bool` | `bool` | | `int` |
| TRUE | `1` | `1` | `true` | `true` | `true` | | `1` |
| FALSE | `0` | `0` | `false` | `false` | `false` | | `0` |

### `NODISCARD PURE static inline BOOL exist_sf(char flag, int argc, char **argv)`
- returns *TRUE* if the *flag* exist in *argv* after `-` sign,
- can be stopped by `--` argument,
- can be "glued together", with other flags, for example `exist_sf('a', 2, {"", "-ab"})` and `exist_sf('b', 2, {"", "-ab"})` will return *TRUE*,
- returns *FALSE* if flag doesn't exist or **at error**.

### `NODISCARD PURE static inline BOOL exist_lf(char *flag, int argc, char **argv)`
- returns *TRUE* if the *flag* exist in *argv* after `--` sign,
- can be stopped by `--` argument,
- can **NOT** be "glued together," with other flags,
- if `=` character is after founden flag, than it ignores it and next characters, for example `exist_lf("a", 2, {"", "--a=b"})` will return *TRUE* (flag values support comming soon),
- returns *FALSE* if flag doesn't exist or **at error**.

## I made it for my own projects, so expect changing API.
