# Awazira.PDF for Go

The Go package calls the separately distributed Awazira.PDF native library via
cgo. This repository contains the Go source and the 1.0.0 C API header.

Use Go 1.22 or later, a C compiler and the Awazira.PDF native library for your
platform. The module path is `github.com/torck-io/awazira-pdf-go`.

```sh
export CGO_ENABLED=1
export CGO_LDFLAGS="-L/path/to/awazira/lib"
go get github.com/torck-io/awazira-pdf-go@v1.0.0
```

Set your platform's library search path so the program can load the library.
On Windows, use a cgo-compatible C compiler and place `awazira_pdf.dll` on
`PATH` or next to your executable.

```go
package main

import (
    "fmt"
    "log"

    awazirapdf "github.com/torck-io/awazira-pdf-go"
)

func main() {
    version, err := awazirapdf.Version()
    if err != nil {
        log.Fatal(err)
    }
    fmt.Println(version)
}
```

The wrapper is licensed under Apache-2.0. The native engine has its own licence
and is distributed separately.
