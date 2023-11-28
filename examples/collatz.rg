# nothing bounds this loop but the arithmetic
fn collatz(start: int) -> int:
    var n: int = start
    var steps: int = 0
    loop n != 1:
        when n % 2 == 0:
            n = n / 2
        otherwise:
            n = 3 * n + 1
        steps = steps + 1
    give steps

say(collatz(27))
give 0
