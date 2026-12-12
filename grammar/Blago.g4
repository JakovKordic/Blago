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
    : logicalOr
    ;

logicalOr
    : logicalOr OR logicalAnd
    | logicalAnd
    ;

logicalAnd
    : logicalAnd AND arithmeticExpression
    | arithmeticExpression
    ;

arithmeticExpression
    : arithmeticExpression (PLUS | MINUS) term
    | term
    ;

term
    : term (MULTIPLY | DIVIDE) factor
    | factor
    ;

factor
    : NOT factor
    | FLOAT_LITERAL
    | INTEGER_LITERAL
    | STRING_LITERAL
    | BOOLEAN_LITERAL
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

AND
    : '&&'
    ;

OR
    : '||'
    ;
NOT
    : '!'
    ;

FLOAT_LITERAL
    : [0-9]+ '.' [0-9]+
    ;

INTEGER_LITERAL
    : [0-9]+
    ;

BOOLEAN_LITERAL
    : 'true'
    | 'false'
    ;

STRING_LITERAL
    : '"' (~["\\] | '\\' .)* '"'
    ;

WHITESPACE
    : [ \t\r\n]+ -> skip
    ;