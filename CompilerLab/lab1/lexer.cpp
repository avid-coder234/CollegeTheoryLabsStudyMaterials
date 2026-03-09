#include <iostream> // For input/output operations (cout, cin)
#include <fstream>  // For file stream operations (ifstream, ofstream)
#include <string>   // For string manipulation
#include <unordered_set> // For efficient lookup of keywords, operators, and symbols
#include <cctype>   // For character classification functions (isalpha, isdigit, isalnum)

// Function to check if a character is a whitespace character
bool isWhitespace(char c) {
    return c == ' ' || c == '\t' || c == '\n' || c == '\r';
}

// Function to check if a string is a keyword
bool isKeyword(const std::string& s, const std::unordered_set<std::string>& keywords) {
    return keywords.count(s) > 0;
}

// Function to check if a character is a single-character operator
bool isSingleCharOperator(char c) {
    return c == '=' || c == '+' || c == '-' || c == '*' || c == '/' ||
           c == '%' || c == '<' || c == '>' || c == '!' || c == '&' ||
           c == '|' || c == '^' || c == '~' || c == '?';
}

// Function to check if a string is a multi-character operator
bool isMultiCharOperator(const std::string& s, const std::unordered_set<std::string>& operators) {
    return operators.count(s) > 0;
}

// Function to check if a character is a symbol/separator
bool isSymbol(char c) {
    return c == '(' || c == ')' || c == '{' || c == '}' || c == '[' ||
           c == ']' || c == ';' || c == ',' || c == '.' || c == ':';
}

int main() {
    // Define sets for keywords, multi-character operators, and single-character symbols
    // These sets allow for quick lookup (average O(1) time complexity)
    std::unordered_set<std::string> keywords = {
        "int", "if", "else", "for", "return", "break", "scanf", "printf",
        "void", "main", "char", "float", "double", "long", "short",
        "struct", "class", "public", "private", "protected", "new", "delete",
        "while", "do", "switch", "case", "default", "const", "static",
        "extern", "sizeof", "typedef", "enum", "union", "goto", "continue",
        "volatile", "register", "signed", "unsigned", "cout", "cin", "namespace",
        "using", "this", "friend", "virtual", "operator", "template", "typename",
        "throw", "try", "catch", "auto", "nullptr", "bool", "true", "false",
        "alignas", "alignof", "asm", "concept", "consteval", "constexpr",
        "constinit", "co_await", "co_return", "co_yield", "decltype", "export",
        "final", "module", "mutable", "noexcept", "override", "requires",
        "static_assert", "thread_local", "typeid", "typename", "using", "wchar_t"
    };

    std::unordered_set<std::string> multi_char_operators = {
        "==", "!=", "<=", ">=", "&&", "||", "++", "--", "+=", "-=", "*=", "/=", "%=",
        "<<", ">>", "&=", "|=", "^=", "->", "::", "...", "<<" /* for cout */, ">>" /* for cin */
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
        return 1; // Indicate an error
    }

    char ch; // Character to read from the input file
    std::string currentToken; // String to build the current token

    // Loop through the input file character by character
    while (inputFile.get(ch)) {
        // 1. Skip Whitespace
        if (isWhitespace(ch)) {
            continue; // Move to the next character
        }

        // 2. Handle Comments
        if (ch == '/') {
            char next_ch;
            if (inputFile.get(next_ch)) { // Peek at the next character
                if (next_ch == '/') { // Single-line comment //
                    // Read until newline
                    std::string comment;
                    while (inputFile.get(ch) && ch != '\n') {
                        comment += ch;
                    }
                    // outputFile << "//" << comment << " : COMMENT\n"; // Optional: output comments
                    continue; // Move to next character after comment
                } else if (next_ch == '*') { // Multi-line comment /* ... */
                    // Read until */
                    std::string comment;
                    while (inputFile.get(ch)) {
                        if (ch == '*') {
                            if (inputFile.get(next_ch) && next_ch == '/') {
                                break; // End of multi-line comment
                            } else {
                                comment += ch; // Not end, add '*' and push back next_ch
                                if (inputFile.good()) inputFile.unget(); // Put back next_ch if it wasn't '/'
                            }
                        } else {
                            comment += ch;
                        }
                    }
                    // outputFile << "/*" << comment << "*/ : COMMENT\n"; // Optional: output comments
                    continue; // Move to next character after comment
                } else { // It's just a division operator
                    outputFile << ch << next_ch << " : OPERATOR\n";
                    continue;
                }
            } else { // '/' is the last character in the file
                outputFile << ch << " : OPERATOR\n";
                continue;
            }
        }

        // 3. Handle Preprocessor Directives
        if (ch == '#') {
            currentToken += ch;
            while (inputFile.get(ch) && ch != '\n' && ch != '\r') {
                currentToken += ch;
            }
            outputFile << currentToken << " : PREPROCESSOR_DIRECTIVE\n";
            currentToken.clear();
            continue;
        }

        // 4. Handle String Literals
        if (ch == '"') {
            currentToken += ch; // Add the opening quote
            while (inputFile.get(ch) && ch != '"') {
                currentToken += ch;
                // Handle escaped quotes within string literals if needed
                if (ch == '\\') {
                    if (inputFile.get(ch)) {
                        currentToken += ch;
                    }
                }
            }
            if (ch == '"') { // Add the closing quote
                currentToken += ch;
            }
            outputFile << currentToken << " : STRING_LITERAL\n";
            currentToken.clear();
            continue;
        }

        // 5. Handle Identifiers and Keywords
        if (std::isalpha(ch) || ch == '_') {
            currentToken += ch;
            while (inputFile.get(ch) && (std::isalnum(ch) || ch == '_')) {
                currentToken += ch;
            }
            // Put the last read character back into the stream if it's not part of the token
            if (inputFile.good()) {
                inputFile.unget();
            }

            if (isKeyword(currentToken, keywords)) {
                outputFile << currentToken << " : KEYWORD\n";
            } else {
                outputFile << currentToken << " : IDENTIFIER\n";
            }
            currentToken.clear();
            continue;
        }

        // 6. Handle Constants (Numeric Literals)
        if (std::isdigit(ch)) {
            currentToken += ch;
            bool hasDecimal = false;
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
        // Check for two-character operators
        std::string twoCharOp;
        twoCharOp += ch;
        char next_ch;
        if (inputFile.get(next_ch)) { // Peek at the next character
            twoCharOp += next_ch;
            if (isMultiCharOperator(twoCharOp, multi_char_operators)) {
                outputFile << twoCharOp << " : OPERATOR\n";
                currentToken.clear();
                continue;
            } else {
                // If it's not a two-character operator, put the next_ch back
                inputFile.unget();
            }
        }

        // Check for single-character operators
        if (isSingleCharOperator(ch)) {
            outputFile << ch << " : OPERATOR\n";
            currentToken.clear();
            continue;
        }

        // 8. Handle Symbols / Separators
        if (isSymbol(ch)) {
            outputFile << ch << " : SYMBOL\n";
            currentToken.clear();
            continue;
        }

        // If none of the above, it's an unrecognized character (or part of a comment/string already handled)
        // For robust lexical analysis, this might be an error. For this exercise, we can ignore or report.
        // std::cerr << "Warning: Unrecognized character '" << ch << "'\n";
    }

    // Close the files
    inputFile.close();
    outputFile.close();

    std::cout << "Lexical analysis complete. Tokens written to 'b.txt'\n";

    return 0; // Indicate successful execution
}
