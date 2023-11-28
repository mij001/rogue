check "gives a number" "give 42" 42
check "arithmetic" "give 2 + 3 * 4" 14
check "parens" "give (2 + 3) * 4" 20
check "modulo" "give 17 % 5" 2
check "negate" "give 10 - -5" 15
check "comparison" "give 0 + (3 < 5)" 1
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
