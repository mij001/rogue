# recursion
fn fib(n: int) -> int:
    when n < 2:
        give n
    give fib(n - 1) + fib(n - 2)

walk i over (10):
    say(fib(i))
give 0
