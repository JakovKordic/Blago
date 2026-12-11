grammar Blago;

program
    : statement* EOF
    ;

statement
    : printStatement
    ;

printStatement
    : PRINT LPAREN INTEGER_LITERAL RPAREN SEMICOLON
    ;

INTEGER_LITERAL
    : [0-9]+
    ;

WHITESPACE
    : [ \t\r\n]+ -> skip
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