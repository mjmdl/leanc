#include <assert.h>
#include <errno.h>
#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define LEAST(X, Y) ((X) < (Y) ? (X) : (Y))
#define GREATEST(X, Y) ((X) > (Y) ? (X) : (Y))

void *memory_new(size_t size)
{
    void *memory = malloc(size);
    if (memory == NULL) abort();
    return memory;
}

void memory_free(void *memory)
{
    free(memory);
}

void *memory_resize(void *memory, size_t size)
{
    memory = realloc(memory, size);
    if (memory == NULL) abort();
    return memory;
}
bool char_is_whitespace(char rune)
{
    return rune == ' ' || rune == '\n' || rune == '\t';
}

bool char_is_digit(char rune)
{
    return ('0' <= rune && rune <= '9');
}

bool char_is_alphabetic(char rune)
{
    return ('a' <= rune && rune <= 'z') || ('A' <= rune && rune <= 'Z');
}

bool char_can_be_word_head(char rune)
{
    return char_is_alphabetic(rune) || rune == '_';
}

bool char_can_be_word_tail(char rune)
{
    return char_can_be_word_head(rune) || char_is_digit(rune);
}

typedef struct String {
    const char *text;
    size_t length;
} String;

#define STRING_FORMAT "%.*s"
#define STRING_ARGS(STRING) (int)(STRING).length, (STRING).text
#define STRING_EMPTY (String){ .text = NULL, .length = 0 }
#define STRING_FROM_LITERAL(LITERAL) \
    (String){ .text = (LITERAL), .length = sizeof (LITERAL) - 1 }

String string_from(const char *text, size_t length)
{
    String string = { .text = text, .length = length };
    return string;
}

size_t cstring_length(const char *cstring)
{
    if (cstring == NULL) return 0;
    size_t length = 0;
    while (cstring[length] != '\0') length++;
    return length;
}

String string_from_cstring(const char *cstring)
{
    return string_from(cstring, cstring_length(cstring));
}

char string_at(String string, size_t index)
{
    if (index >= string.length) return '\0';
    return string.text[index];
}

String string_slice(String string, size_t index, size_t length)
{
    String slice = string_from(string.text, 0);
    if (string.length > 0) {
        index = LEAST(index, string.length - 1);
        slice.text += index;
        slice.length = LEAST(length, string.length - index);
    }
    return slice;
}

String string_slice_word(String lexeme)
{
    if (!char_can_be_word_head(string_at(lexeme, 0))) return STRING_EMPTY;
    size_t length;
    for (length = 1; length < lexeme.length; length++) {
        if (!char_can_be_word_tail(string_at(lexeme, length))) break;
    }
    lexeme.length = length;
    return lexeme;
}

#define STRING_EQUAL_LITERAL(STRING, LITERAL) \
    string_equal(STRING, STRING_FROM_LITERAL(LITERAL))

bool string_equal(String first, String second)
{
    if (first.length != second.length) return false;
    if (first.text == second.text) return true;
    for (size_t i = 0; i < first.length; i++) {
        if (first.text[i] != second.text[i]) return false;
    }
    return true;
}

#define STRING_STARTS_WITH_LITERAL(STRING, LITERAL) \
    string_starts_with(STRING, STRING_FROM_LITERAL(LITERAL))

bool string_starts_with(String string, String prefix)
{
    if (prefix.length > string.length) return false;
    for (size_t i = 0; i < prefix.length; i++) {
        if (string.text[i] != prefix.text[i]) return false;
    }
    return true;
}

#define TOKENS_FOR_EACH_KEYWORD(X) \
    X(TYPEDEF, "typedef", NULL) \
    X(STRUCT, "struct", NULL) \
    X(UNION, "union", NULL) \
    X(ENUM, "enum", NULL) \
    X(VOID, "void", NULL) \
    X(BOOL, "bool", NULL) \
    X(ALT_BOOL, "_Bool", NULL) \
    X(CHAR, "char", NULL) \
    X(SHORT, "short", NULL) \
    X(INT, "int", NULL) \
    X(LONG, "long", NULL) \
    X(SIGNED, "signed", NULL) \
    X(UNSIGNED, "unsigned", NULL) \
    X(BITINT, "_BitInt", NULL) \
    X(FLOAT, "float", NULL) \
    X(DOUBLE, "double", NULL) \
    X(COMPLEX, "_Complex", NULL) \
    X(IMAGINARY, "_Imaginary", NULL) \
    X(DECIMAL32, "_Decimal32", NULL) \
    X(DECIMAL64, "_Decimal64", NULL) \
    X(DECIMAL128, "_Decimal128", NULL) \
    X(CONST, "const", NULL) \
    X(VOLATILE, "volatile", NULL) \
    X(RESTRICT, "restrict", NULL) \
    X(ATOMIC, "_Atomic", NULL) \
    X(AUTO, "auto", NULL) \
    X(REGISTER, "register", NULL) \
    X(STATIC, "static", NULL) \
    X(EXTERN, "extern", NULL) \
    X(THREAD_LOCAL, "thread_local", NULL) \
    X(ALT_THREAD_LOCAL, "_Thread_local", NULL) \
    X(CONSTEXPR, "constexpr", NULL) \
    X(INLINE, "inline", NULL) \
    X(NORETURN, "_Noreturn", NULL) \
    X(ALIGNAS, "alignas", NULL) \
    X(ALT_ALIGNAS, "_Alignas", NULL) \
    X(ALIGNOF, "alignof", NULL) \
    X(ALT_ALIGNOF, "_Alignof", NULL) \
    X(SIZEOF, "sizeof", NULL) \
    X(COUNTOF, "_Countof", NULL) \
    X(TYPEOF, "typeof", NULL) \
    X(TYPEOF_UNQUAL, "typeof_unqual", NULL) \
    X(GENERIC, "_Generic", NULL) \
    X(STATIC_ASSERT, "static_assert", NULL) \
    X(ALT_STATIC_ASSERT, "_Static_assert", NULL) \
    X(TRUE, "true", NULL) \
    X(FALSE, "false", NULL) \
    X(NULLPTR, "nullptr", NULL) \
    X(IF, "if", NULL) \
    X(ELSE, "else", NULL) \
    X(SWITCH, "switch", NULL) \
    X(CASE, "case", NULL) \
    X(DEFAULT, "default", NULL) \
    X(WHILE, "while", NULL) \
    X(DO, "do", NULL) \
    X(FOR, "for", NULL) \
    X(BREAK, "break", NULL) \
    X(CONTINUE, "continue", NULL) \
    X(GOTO, "goto", NULL) \
    X(RETURN, "return", NULL) \
    X(DIRECTIVE_DEFINED, "defined", NULL) \
    X(DIRECTIVE_PRAGMA, "_Pragma", NULL) \
    X(DIRECTIVE_VA_ARGS, "__VA_ARGS__", NULL) \
    X(DIRECTIVE_VA_OPT, "__VA_OPT__", NULL) \
    X(DIRECTIVE_FILE, "__FILE__", NULL) \
    X(DIRECTIVE_LINE, "__LINE__", NULL) \
    X(DIRECTIVE_HAS_INCLUDE, "__has_include", NULL) \
    X(DIRECTIVE_HAS_EMBED, "__has_embed", NULL) \
    X(DIRECTIVE_HAS_C_ATTRIBUTE, "__has_c_attribute", NULL)

#define TOKENS_FOR_EACH_PREPROCESSOR(X) \
    X(HASH_INCLUDE, "#include", NULL) \
    X(HASH_DEFINE, "#define", NULL) \
    X(HASH_UNDEF, "#undef", NULL) \
    X(HASH_IF, "#if", NULL) \
    X(HASH_IFDEF, "#ifdef", NULL) \
    X(HASH_IFNDEF, "#ifndef", NULL) \
    X(HASH_ELSE, "#else", NULL) \
    X(HASH_ELIF, "#elif", NULL) \
    X(HASH_ELIFDEF, "#elifdef", NULL) \
    X(HASH_ELIFNDEF, "#elifndef", NULL) \
    X(HASH_ENDIF, "#endif", NULL) \
    X(HASH_LINE, "#line", NULL) \
    X(HASH_ERROR, "#error", NULL) \
    X(HASH_WARNING, "#warning", NULL) \
    X(HASH_PRAGMA, "#pragma", NULL) \
    X(HASH_EMBED, "#embed", NULL)

#define TOKENS_FOR_EACH_PUNCTUATION(X) \
    X(ROUND_LEFT, "open parenthesis", "(") \
    X(ROUND_RIGHT, "close parenthesis", ")") \
    X(CURL_LEFT, "open curly brace", "{") \
    X(CURL_RIGHT, "close curly brace", "}") \
    X(SQUARE_LEFT, "open square bracket", "[") \
    X(SQUARE_RIGHT, "close square bracket", "]") \
    X(SEMICOLON, "semicolon", ";") \
    X(DOT, "dot", ".") \
    X(ELLIPSIS, "ellipsis", "...") \
    X(EQUAL, "equals", "=") \
    X(EQUAL_EQUAL, "double equals", "==") \
    X(BANG, "exclamation mark", "!") \
    X(BANG_EQUAL, "exclamation equals", "!=") \
    X(AMPERSAND, "ampersand", "&") \
    X(AMPERSAND_AMPERSAND, "double ampersand", "&&") \
    X(AMPERSAND_EQUAL, "ampersand equals", "&=") \
    X(PIPE, "pipe", "|") \
    X(PIPE_PIPE, "double pipe", "||") \
    X(PIPE_EQUAL, "pipe equals", "|=") \
    X(PLUS, "plus", "+") \
    X(PLUS_PLUS, "double plus", "++") \
    X(PLUS_EQUAL, "plus equals", "+=") \
    X(MINUS, "minus", "-") \
    X(MINUS_MINUS, "double minus", "--") \
    X(MINUS_EQUAL, "minus equals", "-=") \
    X(ARROW, "arrow", "->") \
    X(STAR, "asterisk", "*") \
    X(STAR_EQUAL, "asterisk equals", "*=") \
    X(SLASH, "slash", "/") \
    X(SLASH_EQUAL, "slash equals", "/=") \
    X(TILDE, "tilde", "~") \
    X(PERCENT, "percent", "%") \
    X(PERCENT_EQUAL, "percent equals", "%=") \
    X(LESS, "less-than", "<") \
    X(LESS_LESS, "double less-than", "<<") \
    X(LESS_EQUAL, "less-than equals", "<=") \
    X(LESS_LESS_EQUAL, "double less-than equals", "<<=") \
    X(GREATER, "greater-than", ">") \
    X(GREATER_GREATER, "double greater-than", ">>") \
    X(GREATER_EQUAL, "greater-than equals", ">=") \
    X(GREATER_GREATER_EQUAL, "double greater-than equals", ">>=") \
    X(CARET, "caret", "^") \
    X(CARET_EQUAL, "caret equals", "^=") \
    X(QUESTION, "question mark", "?") \
    X(COLON, "colon", ":") \
    X(COLON_COLON, "double colon", "::") \
    X(COMMA, "comma", ",") \
    X(HASH, "hash", "#") \
    X(HASH_HASH, "double hash", "##") \
    X(DIGRAPH_SQUARE_LEFT, "digraph open square bracket", "<:") \
    X(DIGRAPH_SQUARE_RIGHT, "digraph close square bracket", ":>") \
    X(DIGRAPH_CURL_LEFT, "digraph open curly brace", "<%") \
    X(DIGRAPH_CURL_RIGHT, "digraph close curly brace", "%>") \
    X(DIGRAPH_HASH, "digraph hash", "%:") \
    X(DIGRAPH_HASH_HASH, "digraph double hash", "%:%:")

#define TOKENS_FOR_EACH_LITERAL(X) \
    X(IDENTIFIER, "identifier", NULL) \
    X(LITERAL_CHARACTER, "character literal", NULL) \
    X(LITERAL_STRING, "string literal", NULL) \
    X(LITERAL_NUMBER, "number literal", NULL)

#define TOKENS_FOR_EACH(X) \
    X(NONE, "*invalid token*", NULL) \
    X(END_OF_INPUT, "*end of input*", NULL) \
    TOKENS_FOR_EACH_LITERAL(X) \
    TOKENS_FOR_EACH_KEYWORD(X) \
    TOKENS_FOR_EACH_PREPROCESSOR(X) \
    TOKENS_FOR_EACH_PUNCTUATION(X)

typedef enum Token_Kind {
    #define TOKEN_KIND(KIND, NAME, LEXEME) TOKEN_##KIND,
    TOKENS_FOR_EACH(TOKEN_KIND)
    #undef TOKEN_KIND
} Token_Kind;

typedef struct Token {
    Token_Kind kind;
    size_t position;
    size_t length;
} Token;

typedef struct Tokens {
    Token *elements;
    size_t capacity;
    size_t count;
} Tokens;

typedef struct Lexer {
    String code;
    Tokens tokens;
    size_t position;
} Lexer;

typedef struct Punctuation_Match {
    Token_Kind kind;
    size_t length;
} Punctuation_Match;

String token_kind_name(Token_Kind kind)
{
    #define MATCH(KIND, NAME, LEXEME) \
        case TOKEN_##KIND: return STRING_FROM_LITERAL(NAME);

    switch (kind) {
    TOKENS_FOR_EACH(MATCH)
    default: return STRING_EMPTY;
    }

    #undef MATCH
}

String token_kind_lexeme(Token_Kind kind)
{
    #define MATCH(KIND, NAME, PUNCTUATION) \
        case TOKEN_##KIND: \
            return STRING_FROM_LITERAL(PUNCTUATION != NULL ? PUNCTUATION : NAME);

    switch (kind) {
    TOKENS_FOR_EACH(MATCH)
    default: return STRING_EMPTY;
    }

    #undef MATCH
}

bool token_kind_is_literal(Token_Kind kind)
{
    #define MATCH(KIND, LEXEME, OPERATOR) if (kind == TOKEN_##KIND) return true;
    TOKENS_FOR_EACH_LITERAL(MATCH)
    #undef MATCH

    return false;
}

bool token_kind_is_punctuation(Token_Kind kind)
{
    #define MATCH(KIND, LEXEME, OPERATOR) if (kind == TOKEN_##KIND) return true;
    TOKENS_FOR_EACH_PUNCTUATION(MATCH)
    #undef MATCH

    return false;
}

Token_Kind string_match_keyword(String lexeme)
{
    #define MATCH(KIND, LEXEME, OPERATOR) \
        if (STRING_EQUAL_LITERAL(lexeme, LEXEME)) return TOKEN_##KIND;

    TOKENS_FOR_EACH_KEYWORD(MATCH)

    #undef MATCH
    return TOKEN_NONE;
}

Token_Kind string_match_preprocessor(String lexeme)
{
    if (string_at(lexeme, 0) != '#') return TOKEN_NONE;

    #define MATCH(KIND, LEXEME, OPERATOR) \
        if (STRING_EQUAL_LITERAL(lexeme, LEXEME)) return TOKEN_##KIND;

    TOKENS_FOR_EACH_PREPROCESSOR(MATCH)

    #undef MATCH
    return TOKEN_NONE;
}

Punctuation_Match string_match_longest_punctuation(String tail)
{
    Punctuation_Match longest = { .kind = TOKEN_NONE, .length = 0 };

    #define MATCH(KIND, NAME, LEXEME) \
        if (sizeof (LEXEME) - 1 > longest.length && \
            STRING_STARTS_WITH_LITERAL(tail, LEXEME)) \
        { \
            longest = (Punctuation_Match){ \
                .kind = TOKEN_##KIND, .length = sizeof (LEXEME) - 1 }; \
        }

    TOKENS_FOR_EACH_PUNCTUATION(MATCH)

    #undef MATCH
    return longest;
}

Tokens tokens_new(size_t initial_capacity)
{
    Tokens tokens = {
        .elements = memory_new(initial_capacity * sizeof (Token)),
        .capacity = initial_capacity, .count = 0 };
    return tokens;
}

void tokens_free(Tokens *tokens)
{
    memory_free(tokens->elements);
}

Token *tokens_push(Tokens *tokens)
{
    if (tokens->count == tokens->capacity) {
        tokens->capacity *= 2;
        if (tokens->capacity == 0) tokens->capacity = 2;

        tokens->elements = memory_resize(
            tokens->elements, tokens->capacity * sizeof (Token));
    }

    Token *token = tokens->elements + tokens->count;
    tokens->count++;
    return token;
}

Lexer lexer_new(String code)
{
    Lexer lexer = { .code = code, .tokens = tokens_new(1024), .position = 0 };
    return lexer;
}

void lexer_free(Lexer *lexer)
{
    tokens_free(&lexer->tokens);
}

char lexer_peek_by(const Lexer *lexer, ptrdiff_t offset)
{
    return string_at(lexer->code, lexer->position + offset);
}

char lexer_peek(const Lexer *lexer)
{
    return lexer_peek_by(lexer, 0);
}

bool lexer_is_inbounds(const Lexer *lexer)
{
    return lexer->position < lexer->code.length;
}

String lexer_tail_by(const Lexer *lexer, ptrdiff_t steps)
{
    return string_slice(lexer->code, lexer->position + steps, SIZE_MAX - steps);
}

String lexer_tail(const Lexer *lexer)
{
    return lexer_tail_by(lexer, 0);
}

String lexer_lexeme_of_token(const Lexer *lexer, const Token *token)
{
    return string_slice(lexer->code, token->position, token->length);
}

size_t lexer_advance_by(Lexer *lexer, size_t steps)
{
    size_t previous_position = lexer->position;

    lexer->position += steps;
    if (lexer->position > lexer->code.length) {
        lexer->position = lexer->code.length;
    }

    assert(lexer->position >= previous_position);
    return lexer->position - previous_position;
}

size_t lexer_advance(Lexer *lexer)
{
    return lexer_advance_by(lexer, 1);
}

size_t lexer_advance_with_token_by(Lexer *lexer, Token *token, size_t steps)
{
    size_t actual_steps = lexer_advance_by(lexer, steps);
    token->length += actual_steps;
    return actual_steps;
}

size_t lexer_advance_with_token(Lexer *lexer, Token *token)
{
    return lexer_advance_with_token_by(lexer, token, 1);
}

Token *lexer_push_token(Lexer *lexer, Token_Kind kind)
{
    Token *token = tokens_push(&lexer->tokens);
    *token = (Token){ .kind = kind, .length = 0, .position = lexer->position };
    return token;
}

bool lexer_skip_whitespace(Lexer *lexer)
{
    size_t previous_position = lexer->position;
    while (char_is_whitespace(lexer_peek(lexer))) lexer_advance(lexer);
    return lexer->position != previous_position;
}

bool lexer_skip_comment_line(Lexer *lexer)
{
    char rune = lexer_peek(lexer);
    if (rune != '/') return false;

    char next_rune = lexer_peek_by(lexer, 1);
    if (next_rune != '/') return false;

    lexer_advance_by(lexer, 2);

    while (lexer_is_inbounds(lexer)) {
        rune = lexer_peek(lexer);
        lexer_advance(lexer);
        if (rune == '\n') break;
    }

    return true;
}

bool lexer_skip_comment_block(Lexer *lexer)
{
    char rune = lexer_peek(lexer);
    if (rune != '/') return false;

    char next_rune = lexer_peek_by(lexer, 1);
    if (next_rune != '*') return false;

    lexer_advance_by(lexer, 2);

    while (lexer_is_inbounds(lexer)) {
        rune = lexer_peek(lexer);
        lexer_advance(lexer);
        if (rune != '*') continue;

        next_rune = lexer_peek_by(lexer, 1);
        if (next_rune != '/') continue;

        lexer_advance_by(lexer, 2);
        break;
    }

    return true;
}

bool lexer_skip_comment(Lexer *lexer)
{
    return lexer_skip_comment_line(lexer) || lexer_skip_comment_block(lexer);
}

void lexer_skip_dead_code(Lexer *lexer)
{
    while (lexer_is_inbounds(lexer)) {
        if (lexer_skip_whitespace(lexer)) continue;
        if (lexer_skip_comment(lexer)) continue;
        break;
    }
}

Token *lexer_scan_end_of_input(Lexer *lexer)
{
    if (lexer_is_inbounds(lexer)) return NULL;

    return lexer_push_token(lexer, TOKEN_END_OF_INPUT);
}

Token *lexer_scan_word(Lexer *lexer)
{
    bool is_preprocessor = lexer_peek(lexer) == '#';
    String tail = lexer_tail_by(lexer, is_preprocessor ? 1 : 0);
    String lexeme = string_slice_word(tail);
    if (lexeme.length == 0) return NULL;

    Token_Kind kind = TOKEN_NONE;

    if (is_preprocessor) {
        lexeme.text--;
        lexeme.length++;

        kind = string_match_preprocessor(lexeme);
        if (kind == TOKEN_NONE) return NULL;
    } else {
        kind = string_match_keyword(lexeme);
    }

    Token *token = lexer_push_token(
        lexer, kind != TOKEN_NONE ? kind : TOKEN_IDENTIFIER);
    lexer_advance_with_token_by(lexer, token, lexeme.length);
    return token;
}

Token *lexer_scan_literal_number(Lexer *lexer)
{
    char rune = lexer_peek(lexer);
    if (!char_is_digit(rune) &&
        (rune != '.' || !char_is_digit(lexer_peek_by(lexer, 1))))
    {
        return NULL;
    }

    Token *token = lexer_push_token(lexer, TOKEN_LITERAL_NUMBER);
    lexer_advance_with_token(lexer, token);

    bool accepts_sign = false;
    rune = lexer_peek(lexer);
    while (char_is_digit(rune) || rune == '.' || rune == '\'' ||
        char_is_alphabetic(rune) || rune == '_' ||
        ((rune == '+' || rune == '-') && accepts_sign))
    {
        accepts_sign = rune == 'e' || rune == 'E' || rune == 'p' || rune == 'P';

        lexer_advance_with_token(lexer, token);
        rune = lexer_peek(lexer);
    }

    return token;
}

Token *lexer_scan_literal_character(Lexer *lexer)
{
    if (lexer_peek(lexer) != '\'') return NULL;

    bool escaped = lexer_peek_by(lexer, 1) == '\\';
    if (lexer_peek_by(lexer, escaped ? 3 : 2) != '\'') return NULL;

    Token *token = lexer_push_token(lexer, TOKEN_LITERAL_CHARACTER);
    lexer_advance_with_token_by(lexer, token, escaped ? 4 : 3);
    return token;
}

Token *lexer_scan_literal_string(Lexer *lexer)
{
    if (lexer_peek(lexer) != '"') return NULL;
    lexer_advance(lexer);

    Token *token = lexer_push_token(lexer, TOKEN_LITERAL_STRING);
    while (lexer_is_inbounds(lexer)) {
        char rune = lexer_peek(lexer);
        if (rune == '"') { lexer_advance(lexer); break; }
        if (rune == '\\') lexer_advance_with_token(lexer, token);

        lexer_advance_with_token(lexer, token);
    }

    return token;
}

Token *lexer_scan_literal(Lexer *lexer)
{
    Token *token;
    if ((token = lexer_scan_literal_number(lexer)) != NULL) return token;
    if ((token = lexer_scan_literal_character(lexer)) != NULL) return token;
    if ((token = lexer_scan_literal_string(lexer)) != NULL) return token;
    return NULL;
}

Token *lexer_scan_punctuation(Lexer *lexer)
{
    String tail = lexer_tail(lexer);
    Punctuation_Match match = string_match_longest_punctuation(tail);
    if (match.kind == TOKEN_NONE) return NULL;

    Token *token = lexer_push_token(lexer, match.kind);
    lexer_advance_with_token_by(lexer, token, match.length);
    return token;
}

Token *lexer_scan_token(Lexer *lexer)
{
    lexer_skip_dead_code(lexer);

    Token *token;
    if ((token = lexer_scan_end_of_input(lexer)) != NULL) return token;
    if ((token = lexer_scan_word(lexer)) != NULL) return token;
    if ((token = lexer_scan_literal(lexer)) != NULL) return token;
    if ((token = lexer_scan_punctuation(lexer)) != NULL) return token;

    token = lexer_push_token(lexer, TOKEN_NONE);
    lexer_advance_with_token(lexer, token);
    return token;
}

Tokens *lexer_scan_all_tokens(Lexer *lexer)
{
    while (lexer_scan_token(lexer)->kind != TOKEN_END_OF_INPUT);

    return &lexer->tokens;
}

#define PRINT_LINE_AND_ERRNO(...) \
    do { \
        fprintf(stderr, __VA_ARGS__); \
        if (errno != 0) { \
            fprintf(stderr, ": %s\n", strerror(errno)); \
        } else { \
            fprintf(stderr, ".\n"); \
        } \
    } while (0)

String file_read_all_text(String path)
{
    errno = 0;
    FILE *file = fopen(path.text, "rb");
    if (file == NULL) {
        PRINT_LINE_AND_ERRNO("Failed to open file "STRING_FORMAT,
            STRING_ARGS(path));
        return STRING_EMPTY;
    }

    long length = 0;
    errno = 0;
    if (fseek(file, 0, SEEK_END) < 0 ||
        (length = ftell(file)) < 0 ||
        fseek(file, 0, SEEK_SET) < 0)
    {
        PRINT_LINE_AND_ERRNO("Failed to find length of file "STRING_FORMAT,
            STRING_ARGS(path));
        fclose(file);
        return STRING_EMPTY;
    }

    char *text = memory_new(length + 1);
    if (fread(text, 1, (size_t)length, file) != (size_t)length) {
        PRINT_LINE_AND_ERRNO("Failed to read file "STRING_FORMAT,
            STRING_ARGS(path));
        free(text);
        fclose(file);
        return STRING_EMPTY;
    }

    fclose(file);
    text[length] = '\0';
    return string_from(text, (size_t)length);
}

void file_free(String *content)
{
    memory_free((void *)content->text);
}

int main(int argc, char **argv)
{
    if (argc != 2) {
        fprintf(stderr, "USAGE: %s source.c\n", argv[0]);
        return EXIT_FAILURE;
    }

    String code = file_read_all_text(string_from_cstring(argv[1]));
    if (code.text == 0) return EXIT_FAILURE;

    Lexer lexer = lexer_new(code);
    lexer_scan_all_tokens(&lexer);
    for (size_t i = 0; i < lexer.tokens.count; i++) {
        Token *token = lexer.tokens.elements + i;
        String kind_name = token_kind_name(token->kind);
        printf("Token #%zu: "STRING_FORMAT, i + 1, STRING_ARGS(kind_name));

        if (token_kind_is_literal(token->kind)) {
            String lexeme = lexer_lexeme_of_token(&lexer, token);
            printf(" `"STRING_FORMAT"`\n", STRING_ARGS(lexeme));
        } else if (token_kind_is_punctuation(token->kind)) {
            String lexeme = token_kind_lexeme(token->kind);
            printf(" `"STRING_FORMAT"`\n", STRING_ARGS(lexeme));
        } else {
            printf("\n");
        }
    }
    lexer_free(&lexer);

    file_free(&code);
    return EXIT_SUCCESS;
}
