grammar Blago;

program
    : statement* EOF
    ;

statement
    : printStatement
    | ifStatement
    ;

printStatement
    : PRINT LPAREN expression RPAREN SEMICOLON
    ;

ifStatement
    : IF LPAREN expression RPAREN block (ELSE IF LPAREN expression RPAREN block)* (ELSE block)?
    ;

block
    : LBRACE statement* RBRACE
    ;

expression
    : logicalOr
    ;

logicalOr
    : logicalOr OR logicalAnd
    | logicalAnd
    ;

comparisonExpression
    : arithmeticExpression (EQUAL | NOT_EQUAL | LESS | LESS_EQUAL | GREATER | GREATER_EQUAL) arithmeticExpression
    | arithmeticExpression
    ;

logicalAnd
    : logicalAnd AND comparisonExpression
    | comparisonExpression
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

GREATER_EQUAL
    : '>='
    ;

LESS_EQUAL
    : '<='
    ;

EQUAL
    : '=='
    ;

NOT_EQUAL
    : '!='
    ;

GREATER
    : '>'
    ;

LESS
    : '<'
    ;

IF
    : 'if'
    ;

ELSE
    : 'else'
    ;

LBRACE
    : '{'
    ;

RBRACE
    : '}'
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