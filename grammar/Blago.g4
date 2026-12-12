grammar Blago;

program
    : statement* EOF
    ;

statement
    : printStatement
    ;

printStatement
    : PRINT LPAREN expression RPAREN SEMICOLON
    ;

expression
    : expression (PLUS | MINUS) term
    | term
    ;

term
    : term (MULTIPLY | DIVIDE) factor
    | factor
    ;

factor
    : FLOAT_LITERAL
    | INTEGER_LITERAL
    | STRING_LITERAL
    | LPAREN expression RPAREN
    ;

PRINT
    : 'print'
    ;

LPAREN
    : '('
    ;

RPAREN
    : ')'
    ;

SEMICOLON
    : ';'
    ;

PLUS
    : '+'
    ;

MINUS
    : '-'
    ;

MULTIPLY
    : '*'
    ;

DIVIDE
    : '/'
    ;

FLOAT_LITERAL
    : [0-9]+ '.' [0-9]+
    ;

INTEGER_LITERAL
    : [0-9]+
    ;

STRING_LITERAL
    : '"' (~["\\] | '\\' .)* '"'
    ;

WHITESPACE
    : [ \t\r\n]+ -> skip
    ;