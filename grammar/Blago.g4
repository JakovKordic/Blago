grammar Blago;

program
    : (functionDeclaration | statement)* EOF
    ;

functionDeclaration
    : returnType? IDENTIFIER LPAREN parameterList? RPAREN block
    ;

parameterList
    : parameter (COMMA parameter)*
    ;

parameter
    : type IDENTIFIER
    ;

statement
    : printStatement
    | ifStatement
    | variableDeclaration
    | assignment
    | whileStatement
    | forStatement
    | breakStatement
    | continueStatement
    | returnStatement
    | functionCallStatement
    ;

functionCallStatement
    : functionCall SEMICOLON
    ;

returnStatement
    : RETURN expression? SEMICOLON
    ;

forStatement
    : FOR LPAREN forInitializer? SEMICOLON expression? SEMICOLON forUpdate? RPAREN block
    ;

forInitializer
    : type IDENTIFIER ASSIGN expression
    | IDENTIFIER ASSIGN expression
    ;

forUpdate
    : IDENTIFIER ASSIGN expression
    ;

whileStatement
    : WHILE LPAREN expression RPAREN block
    ;

variableDeclaration
    : type IDENTIFIER (ASSIGN expression)? SEMICOLON
    ;

assignment
    : IDENTIFIER ASSIGN expression SEMICOLON
    ;

type
    : INT
    | FLOAT
    | STRING
    | BOOL
    | CHAR
    ;

returnType
    : type
    | VOID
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

breakStatement
    : BREAK SEMICOLON
    ;

continueStatement
    : CONTINUE SEMICOLON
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
    : term (MULTIPLY | DIVIDE | MODULO) factor
    | factor
    ;

factor
    : (PLUS | MINUS | NOT) factor
    | FLOAT_LITERAL
    | INTEGER_LITERAL
    | STRING_LITERAL
    | CHAR_LITERAL
    | BOOLEAN_LITERAL
    | variable
    | functionCall
    | LPAREN expression RPAREN
    ;

variable
    : IDENTIFIER
    ;

functionCall
    : IDENTIFIER LPAREN argumentList? RPAREN
    ;

argumentList
    : expression (COMMA expression)*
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

COMMA
    : ','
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

MODULO
    : '%'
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

WHILE
    : 'while'
    ;

FOR
    : 'for'
    ;

LBRACE
    : '{'
    ;

RBRACE
    : '}'
    ;

BREAK
    : 'break'
    ;

CONTINUE
    : 'continue'
    ;

RETURN
    : 'return'
    ;

INT
    : 'int'
    ;

FLOAT
    : 'float'
    ;

STRING
    : 'string'
    ;

BOOL
    : 'bool'
    ;

CHAR
    : 'char'
    ;

VOID
    : 'void'
    ;

ASSIGN
    : '='
    ;

FLOAT_LITERAL
    : [0-9]+ '.' [0-9]+
    ;

INTEGER_LITERAL
    : [0-9]+
    ;

CHAR_LITERAL
    : '\'' (~['\\] | '\\' .) '\''
    ;

BOOLEAN_LITERAL
    : 'true'
    | 'false'
    ;

STRING_LITERAL
    : '"' (~["\\] | '\\' .)* '"'
    ;

IDENTIFIER
    : [a-zA-Z_][a-zA-Z0-9_]*
    ;

WHITESPACE
    : [ \t\r\n]+ -> skip
    ;