
# Compilador
El objetivo de este trabajo es crear un **compilador** capaz de detectar _declaraciones léxica y sintácticamente correctas_, así como describir correctamente el "significado" de cada una en castellano. En esencia, se trata de un traductor de declaraciones en C, a Lenguaje Natural <br>
El trabajo se divide en 2 partes, el **Scanner** y el **Parser**. 
# Scanner
El Scanner, o Analizador Léxico recibe la unidad de traducción, detecta los lexemas que la componen y devuelve una secuencia de tokens. Un lexema es una subcadena que respeta un determinado patrón léxico, por lo que a continuación definimos los diferentes lexemas que puede reconocer nuestra implementación


## Lexemas
Trabajaremos unicamente con declaraciones, no inicializaciones, por lo que trabajaremos con los siguientes tipos de lexemas:
- Identificadores --> Son infinitos, ej: int, x, a, f...
- Literales numéricas (en decimal) --> son infinitos
- Operadores --> Solo 5: ( ) * [ ]
- Puntuadores --> Solo 1: ;

## Especificación
Debemos especificar los patrones léxicos de cada tipo de lexema de las siguientes formas:
- Lenguaje Natural (Castellano) <br>
  <ins>Identificadores:</ins><br>
   Debe empezar como mínimo con un caracter del alfabeto castellano o __ , que puede estar seguido por uno o más dígitos decimales, caracteres del alfabeto o  __ <br>
  
  <ins>Literales Numéricos:</ins><br>
   Debe empezar como mínimo con un dígito decimal distinto de 0, que puede estar seguido por dígitos decimales <br>
   
  <ins>Operadores:</ins><br>
   Solo son: (, ), [, ], * <br>
   
  <ins>Puntuadores:</ins><br>
   Sólo es ;  <br>
  
- Expresión Regular <br>
  <ins>Identificadores</ins><br>
  `[a-zA-Z_][a-zA-Z0-9_]*`

  <ins>Literales Numéricos</ins><br>
  `[1-9][0-9]*`

  <ins>Operadores</ins><br>
  `[*] | [(] | [)] | [[] | []]`

  <ins>Puntuadores</ins><br>
  `;`
  
- Gramática Formal <br>
  l Є [a-z, A-Z, _] <br>
  d Є {0,1,2,3,4,5,6,7,8,9} <br>
  n Є {1,2,3,4,5,6,7,8,9} <br>
  <ins>Identificadores</ins><br>
  G = ({J, C}, {l, d}, P, J) <br>
  con P siendo: <br>
  J -> lC <br>
  C -> lC | dC | ʎ <br>
  
  <ins>Literales Numéricos</ins><br>
  G = ({L, D}, {d}, P, L) <br>
  con P siendo: <br>
  L -> nD <br>
  D -> dD | ʎ <br>

  <ins>Operadores</ins><br>
  G = ({O}, {(, ), *, [, ]}, P, O) <br>
  con P siendo: <br>
  O -> ( | ) | * | [ | ] <br>

  <ins>Puntuadores</ins><br>
  G = ({Q}, {;}, P, Q) <br>
  con P siendo: <br>
  Q -> ;

## Autómatas Finitos (AF)

A continuación se especifican los AF de cada patrón léxico.  
Cada autómata se define como una 5-upla:

M = (Q, Σ, T, q₀, F)

- Q: conjunto de estados  
- Σ: alfabeto de entrada (particiones definidas en PatronesLexicos.gv)  
- T: función de transición (T: Q × Σ → Q)  
- q₀ ∈ Q: estado inicial  
- F ⊆ Q: conjunto de estados de aceptación  

---

### Identificadores
- Q = { -, + }  
- Σ = C ∪ d, con:  
  * C ∈ ASCII − {0..9,@} (letra o subrayado)  
  * d ∈ {0..9}  
- q₀ = -  
- F = { + }  

| Estado | Entrada | Próximo estado |
|--------|---------|----------------|
| -      | C       | + |
| +      | C       | + |
| +      | d       | + |

---

### Literales Numéricos
- Q = { -, + }  
- Σ = d ∪ D, con:  
  * d ∈ {1..9} (primer dígito)  
  * D ∈ {0..9} (dígitos siguientes)  
- q₀ = -  
- F = { + }  

| Estado | Entrada | Próximo estado |
|--------|---------|----------------|
| -      | d       | + |
| +      | D       | + |

---

### Operadores
- Q = { -, + }  
- Σ = o, con:  
  * o ∈ { ( , ) , * , [ , ] }  
- q₀ = -  
- F = { + }  

| Estado | Entrada | Próximo estado |
|--------|---------|----------------|
| -      | o       | + |

---

### Puntuadores
- Q = { -, + }  
- Σ = { ; }  
- q₀ = -  
- F = { + }  

| Estado | Entrada | Próximo estado |
|--------|---------|----------------|
| -      | ;       | + |

## Implementación del Scanner
Deberá ser en módulos, por lo que existirán los siguientes archivos:
- Interfaz: Scanner.h
- Implementación: Scanner.c
- Prueba: ScannerTest.c <br>
## Aclaraciones sobre la implementación del Scanner
- Tomamos como máximo 31 caracteres para Identificadores y Literales, el mínimo establecido por la especificación de C
- El '0' fuera de cualquier estructura es considerado un error léxico, porque no puede ser un literal, estos empiezan con dígitos de 1 a 9
- Cuando el scanner detecta un error léxico muestra por pantalla una leyenda que describe el error y deja de leer caracteres

# Parser
El Parser o Analizador Sintáctico recibirá la secuencia de tokens identificados por el Scanner y detectará las combinaciones válidas de estos, basándose en la sintáxis de las declaraciones en C, para luego describir adecuadamente de que tipo de estructura se trata
## Sintáxis de las declaraciones
```
declaracion:
    tipo dcl;
dcl:
    * (opt) dcl-directa
dcl-directa:
    name
    (dcl)
    dcl-directa ()
    dcl-directa [LIT (opt) ]
```
Donde tanto tipo como name tienen la estructura de identificadores.

## Aclaraciones sobre la implementación del Parser
- Cuando el parser detecta un error sintáctico muestra por pantalla una leyenda que describe el error y deja de leer declaraciones
- El parser es capaz de detectar un único error a la vez. En caso de que se detecten múltiples errores tienen prioridad la ausencia de paréntesis o corchetes de cierre por sobre la ausencia de un ;
- Si encuentra un error léxico, detectado por el scanner, se muestra por pantalla una leyenda que describe el error y deja de leer caracteres
