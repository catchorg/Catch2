<a id="top"></a>
# Clara command line parser

Catch2 uses Clara to parse command line arguments. When supplying your own
`main`, you can extend the parser returned by `Catch::Session::cli()`.
See [Supplying main() yourself](own-main.md#adding-your-own-command-line-options)
for the session integration example.

## Composing a parser

`Opt` binds an option to a variable. Add one or more names with `[]` and a
help description with `()`. A boolean variable binds a flag without a value.
Use `|` to combine parsers. The bound variables must outlive the parser.

This example checks the help flag after parsing before using the other values.

```cpp
#include <catch2/internal/catch_clara.hpp>
#include <iostream>
#include <string>

int main( int argc, char* argv[] ) {
    bool help = false;
    bool verbose = false;
    int count = 1;
    std::string input;
    using namespace Catch::Clara;
    auto cli = Parser() | Help( help )
        | Opt( verbose )["-v"]["--verbose"]( "show details" )
        | Opt( count, "count" )["-n"]["--count"]( "number of items" )
        | Arg( input, "input" )( "input name" );

    auto result = cli.parse( Args( argc, argv ) );
    if ( !result ) {
        std::cerr << result.errorMessage() << '\n';
        return 1;
    }
    if ( help ) {
        std::cout << cli << '\n';
        return 0;
    }
    if ( verbose ) {
        std::cout << input << ": " << count << '\n';
    }
    return 0;
}
```

`Arg` consumes a positional argument. Options bound to a vector
can be repeated to collect multiple values. A callable taking one value can
also be bound to an option. Use `accept_many` when that callable should accept
repeated occurrences.

```cpp
std::vector<std::string> names;
auto cli = Catch::Clara::Parser()
    | Catch::Clara::Opt( names, "name" )["--name"];
```

For a callable binding, pass `Catch::Clara::accept_many` as the first
argument to `Opt` to accept repeated occurrences.

Callables can return `void` or a `Catch::Clara::ParserResult`. For example,
return `ParserResult::runtimeError( "message" )` to reject a value or
`ParserResult::ok( ParseResultType::Matched )` to accept it. Parsing errors
are available through `errorMessage()` on the result of `parse`.

The Clara types live in an internal header and may change with Catch2.
For Catch2 tests, prefer extending `session.cli()` and setting the composed
parser with `session.cli( cli )` before calling `session.applyCommandLine()`.

[Home](Readme.md#top)
