# LMSP
### The Developer's choice for syntax checking of own definitions
#### v0.0.1

The library `lmsp` is design to be used for syntax and type definition checks and semantic
assertions. It can be defined in bundles of syntax-semantic-grammar-definitions to check,
if a given syntax-and-semantics is to be validated or not. For former convention, types are
to be desigend in `Typescript`, validating functions with `coffeescript`-function-definitions
and all over all the structure is to be validated with `LuaStructured` and `LispGoTypes` to
have the full assertions of semantiques and syntax enabled.

The given library enables you to persistent define your own grammar and syntax to enable your
language dialect to be able to use the full grammar of a given lexer and compiler for yourself
usage definitions.

In later releases a compiler will be defined to compile your dialect to C/Go/C++/Js.