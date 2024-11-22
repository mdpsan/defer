# defer

RAII scope guard for C++. Execute cleanup code when scope exits.

## Usage

```cpp
#include "defer.hpp"
using namespace defer;

void example() {
    FILE* f = fopen("file.txt", "r");
    defer { fclose(f); };

    // f automatically closed on scope exit
}
```

## API

- `defer { ... };` - Execute block on scope exit
- `make_guard(fn)` - Create guard from callable
- `guard.dismiss()` - Cancel deferred execution
