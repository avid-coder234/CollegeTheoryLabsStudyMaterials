#include <iostream>      // For input/output operations (cout, cin, cerr)
#include <fstream>       // For file stream operations (ifstream, ofstream)
#include <string>        // For string manipulation
#include <unordered_set> // For efficient lookup of keywords, operators, and symbols
#include <cctype>        // For character classification functions (isalpha, isdigit, isalnum)

// Function to check if a character is a whitespace character
bool isWhitespace(char c) {
    return c == ' ' || c == '\t' || c == '\n' || c == '\r';
}

// Function to check if a string is a C keyword
bool isCKeyword(const std::string& s, const std::unordered_set<std::string>& keywords) {
    return keywords.count(s) > 0;
}

// Function to check if a character is a single-character operator in C
bool isSingleCharCOperator(char c) {
    return c == '=' || c == '+' || c == '-' || c == '*' || c == '/' ||
           c == '%' || c == '<' || c == '>' || c == '!' || c == '&' ||
           c == '|' || c == '^' || c == '~' || c == '?';
}

// Function to check if a string is a multi-character operator in C
bool isMultiCharCOperator(const std::string& s, const std::unordered_set<std::string>& operators) {
    return operators.count(s) > 0;
}

// Function to check if a character is a symbol/separator in C
bool isCSymbol(char c) {
    return c == '(' || c == ')' || c == '{' || c == '}' || c == '[' ||
           c == ']' || c == ';' || c == ',' || c == '.' || c == ':';
}

int main() {
    // Define sets for C keywords and multi-character operators
    // These sets are crucial for efficient token classification.
    std::unordered_set<std::string> c_keywords = {
        "auto", "break", "case", "char", "const", "continue", "default", "do",
        "double", "else", "enum", "extern", "float", "for", "goto", "if",
        "int", "long", "register", "return", "short", "signed", "sizeof", "static",
        "struct", "switch", "typedef", "union", "unsigned", "void", "volatile",
        "while", "printf", "scanf", "main", "include", "math", "stdio" // Common C functions/headers often treated as keywords in simple lexers
    };

    std::unordered_set<std::string> c_multi_char_operators = {
        "==", "!=", "<=", ">=", "&&", "||", "++", "--", "+=", "-=", "*=", "/=", "%=",
        "<<", ">>", "&=", "|=", "^=", "->", "::" // C++ specific '::' but common in C++ context
    };

    // Open the input file (a.c) for reading
    std::ifstream inputFile("a.c");
    // Open the output file (b.txt) for writing
    std::ofstream outputFile("b.txt");

    // Check if input file opened successfully
    if (!inputFile.is_open()) {
        std::cerr << "Error: Could not open input file 'a.c'\n";
        return 1; // Indicate an error
    }

    // Check if output file opened successfully
    if (!outputFile.is_open()) {
        std::cerr << "Error: Could not open output file 'b.txt'\n";
        inputFile.close(); // Close input file before exiting
        return 1; // Indicate an error
    }

    char ch; // Character to read from the input file
    std::string currentToken; // String to build the current token

    // Loop through the input file character by character
    while (inputFile.get(ch)) {
        // 1. Skip Whitespace characters
        if (isWhitespace(ch)) {
            continue; // Move to the next character without processing
        }

        // 2. Handle Comments (C-style comments: // and /* */)
        if (ch == '/') {
            char next_ch;
            if (inputFile.get(next_ch)) { // Peek at the next character
                if (next_ch == '/') { // Single-line comment //
                    // Read and discard characters until a newline
                    while (inputFile.get(ch) && ch != '\n');
                    continue; // Move to next character after comment
                } else if (next_ch == '*') { // Multi-line comment /* ... */
                    // Read and discard characters until "*/" is found
                    while (inputFile.get(ch)) {
                        if (ch == '*') {
                            if (inputFile.get(next_ch) && next_ch == '/') {
                                break; // End of multi-line comment found
                            } else {
                                // Not the end, put next_ch back if it wasn't '/'
                                if (inputFile.good()) inputFile.unget();
                            }
                        }
                    }
                    continue; // Move to next character after comment
                } else { // It's just a division operator, put next_ch back
                    if (inputFile.good()) inputFile.unget();
                }
            } else { // '/' is the last character in the file, treat as operator
                // No need to unget, as it's EOF
            }
        }

        // 3. Handle Preprocessor Directives (e.g., #include, #define)
        if (ch == '#') {
            currentToken += ch;
            // Read until newline or end of file
            while (inputFile.get(ch) && ch != '\n' && ch != '\r') {
                currentToken += ch;
            }
            outputFile << currentToken << " : PREPROCESSOR_DIRECTIVE\n";
            currentToken.clear();
            continue;
        }

        // 4. Handle String Literals (e.g., "Hello World")
        if (ch == '"') {
            currentToken += ch; // Add the opening quote
            while (inputFile.get(ch) && ch != '"') {
                currentToken += ch;
                // Handle escaped quotes within string literals (e.g., "He said \"Hello\"")
                if (ch == '\\') {
                    if (inputFile.get(ch)) { // Read the escaped character
                        currentToken += ch;
                    }
                }
            }
            if (ch == '"') { // Add the closing quote if found
                currentToken += ch;
            }
            outputFile << currentToken << " : STRING_LITERAL\n";
            currentToken.clear();
            continue;
        }

        // 5. Handle Identifiers and Keywords
        if (std::isalpha(ch) || ch == '_') {
            currentToken += ch;
            // Read subsequent alphanumeric characters or underscores
            while (inputFile.get(ch) && (std::isalnum(ch) || ch == '_')) {
                currentToken += ch;
            }
            // Put the last read character back if it's not part of the token
            if (inputFile.good()) {
                inputFile.unget();
            }

            if (isCKeyword(currentToken, c_keywords)) {
                outputFile << currentToken << " : KEYWORD\n";
            } else {
                outputFile << currentToken << " : IDENTIFIER\n";
            }
            currentToken.clear();
            continue;
        }

        // 6. Handle Constants (Numeric Literals: integers, floats)
        if (std::isdigit(ch)) {
            currentToken += ch;
            bool hasDecimal = false;
            // Read subsequent digits or a single decimal point
            while (inputFile.get(ch) && (std::isdigit(ch) || (ch == '.' && !hasDecimal))) {
                if (ch == '.') {
                    hasDecimal = true;
                }
                currentToken += ch;
            }
            // Put the last read character back
            if (inputFile.good()) {
                inputFile.unget();
            }
            outputFile << currentToken << " : CONSTANT\n";
            currentToken.clear();
            continue;
        }

        // 7. Handle Operators (Multi-character first, then single-character)
        std::string twoCharOp;
        twoCharOp += ch;
        char next_ch_peek;
        if (inputFile.get(next_ch_peek)) { // Peek at the next character
            twoCharOp += next_ch_peek;
            if (isMultiCharCOperator(twoCharOp, c_multi_char_operators)) {
                outputFile << twoCharOp << " : OPERATOR\n";
                currentToken.clear();
                continue;
            } else {
                // If not a multi-character operator, put the peeked character back
                if (inputFile.good()) {
                    inputFile.unget();
                }
            }
        }

        // Check for single-character operators
        if (isSingleCharCOperator(ch)) {
            outputFile << ch << " : OPERATOR\n";
            currentToken.clear();
            continue;
        }

        // 8. Handle Symbols / Separators
        if (isCSymbol(ch)) {
            outputFile << ch << " : SYMBOL\n";
            currentToken.clear();
            continue;
        }

        // If control reaches here, it means the character was not recognized.
        // For this simplified lexer, we just skip it. In a real compiler, this would be an error.
        // std::cerr << "Warning: Unrecognized character '" << ch << "'\n";
    }

    // Close the files
    inputFile.close();
    outputFile.close();

    std::cout << "Lexical analysis complete. Tokens written to 'b.txt'\n";

    return 0; // Indicate successful execution
}
