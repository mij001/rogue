check "gives a number" "give 42" 42
check "arithmetic" "give 2 + 3 * 4" 14
check "parens" "give (2 + 3) * 4" 20
check "modulo" "give 17 % 5" 2
check "negate" "give 10 - -5" 15
check "comparison" "when 3 < 5:
    give 1
give 0" 1
check "let and use" "let x: int = 4
let y: int = 6
give x * y" 24
check "var can move" "var n: int = 1
n = n + 41
give n" 42
check "say prints" "say(42)
give 0" 0 "42"
check "comment ignored" "# nothing
give 5" 5
check "when takes the branch" "when 1 < 2:
    give 7
give 9" 7
check "otherwise runs" "when 1 > 2:
    give 7
give 9" 9
check "orwhen" "let x: int = 3
when x == 1:
    give 10
orwhen x == 3:
    give 30
give 99" 30
check "loop counts" "var n: int = 0
var s: int = 0
loop n < 5:
    s = s + n
    n = n + 1
give s" 10
check "walk over a count" "var s: int = 0
walk i over (5):
    s = s + i
give s" 10
check "walk from a start" "var s: int = 0
walk i over (2, 5):
    s = s + i
give s" 9
check "and or not" "when not no and (yes or no):
    give 3
give 0" 3
check "function call" "fn sq(a: int) -> int:
    give a * a
give sq(7)" 49
check "two parameters" "fn add(a: int, b: int) -> int:
    give a + b
give add(20, 22)" 42
check "recursion" "fn fact(n: int) -> int:
    when n < 2:
        give 1
    give n * fact(n - 1)
give fact(5)" 120
check "alloc, store, load" "var p: ptr = alloc(3)
p[0] = 11
p[1] = 22
p[2] = 33
let s: int = p[0] + p[1] + p[2]
free(p, 3)
give s" 66
check "defer frees on the way out" "fn run() -> int:
    var p: ptr = alloc(2)
    defer free(p, 2)
    p[0] = 40
    p[1] = 2
    give p[0] + p[1]
give run()" 42
refuse "bool into an int" "let x: int = yes
give 0"
refuse "int where bool is wanted" "when 1:
    give 1
give 0"
refuse "writing to a let" "let x: int = 1
x = 2
give 0"
refuse "undeclared name" "say(nope)
give 0"
refuse "wrong argument count" "fn f(a: int) -> int:
    give a
give f(1, 2)"
refuse "wrong argument type" "fn f(a: int) -> int:
    give a
give f(yes)"
refuse "comparing int with bool" "when 1 == yes:
    give 1
give 0"
refuse "indexing an int" "let x: int = 1
give x[0]"
refuse "declaring the same name twice" "let x: int = 1
let x: int = 2
give 0"
