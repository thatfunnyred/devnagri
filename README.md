# देवनागरी;

It is a interpreted programming language written in C++. The overall syntax doesn't relate to the name written in "hindi", the language consists of english keywords. The goal is to make a language up to a point to which I can create a standalone simple game with it.

### Tech Stack: C++, G++ 

## Screenshots
![Screenshot of the language](resources/show-case.png)

## Features
- Basic arithmetic, user defined functions and variables.
- Scopes, native functions.
  ### Upcoming
    - string literals, classes, type definition, complex data types.
    - Native functions for basic math.
    - Better error logs.
    - Multi file system to be interpreted and used together for bigger projects.

## Structure
```
devnagri/
│
├── code/
│   └── main.dn #Devnagri code file to be interpreted
│
├── external dependencies/
│   └── syntax/
│       └── dn/ #vscode extension for syntax of devnagri
│
├── include/ #contains header files
│
├── src/
│   │
│   ├── frontend/         
│   │   ├── AST.cpp #includes AST structs 
│   │   ├── Lexer.cpp #stores token type and tokenize function
│   │   └── Parser.cpp #parses the token into an AST
│   │
│   ├── runtime/
│   │   ├── native/
│   │   │   └── functions/
│   │   │       └── NativeFunctions.cpp #includes native funcs, i.e. PRINT()
│   │   │       
│   │   ├── Environment.cpp #sets scope for functions and variables
│   │   ├── Interpreter.cpp #interprets the AST into runtime values
│   │   └── Values.cpp #stores data structure for runtime value
│   │    
│   └── main.cpp
│       
├── test/
│   └── devnagri.exe #compiled file of the project
│
├── compile.bat #"./compile" helps compile the file with a shorthand
├── package.json
├── LISENSE
└── README.md
```

## Installation

```bash
git clone https://github.com/thatfunnyred/devnagri.git
cd devnagri
./test/devnagri.exe
```

 **Compilation:** Install g++ and run `./compile.bat` inside the project directory.

### Syntax Highlighting
Inorder to achieve syntax highlighting for the project you need to have vscode, copy `external dependencies\syntax\dn` and paste it in `C:\Users\{user}\.vscode\extensions`

## Syntax
*The language is supposed to be light weight and require minimal overhead.*

### Variable 
'LET' definition creates variables that can be reassigned, no type is needed to be mentioned.
``` 
LET x = 4 
LET yes = TRUE
```

'CONST' definition creates variables that cannot be reassigned, again no type is needed to be mentioned.
``` 
CONST x = 4 
CONST yes = TRUE
```

### Arithmetic Expression
You can perform arithmetic operation normally as in any other main stream language.
```
LET a = 10 + 20;
LET b = 30 - 10;
LET c = 5 * 5;
LET d = 20 / 2;
```

You can also perform arithmetic operation with the use of keywords, such as 'ADD' or 'SUBTRACT'.
```
LET a = 10 ADD 20;
LET b = 30 SUBTRACT 10;
```

### Function Definition
User-defined functions can be declared using the FN keyword. A function implicitly returns the last evaluated expression within its scope.
```
FN add(a, b) {
    a + b;
}
```

### Native Functions

#### `PRINT()`
- Prints the arguments passed to the function.
- Example: `PRINT(X, 12, TRUE)`

## License
This project is licensed under the Apache License 2.0.
You are free to use, modify, and distribute this project under the terms and conditions of the license.