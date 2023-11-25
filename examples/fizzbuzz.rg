# -1 fizz, -2 buzz, -3 both
walk i over (1, 16):
    when i % 15 == 0:
        say(-3)
    orwhen i % 3 == 0:
        say(-1)
    orwhen i % 5 == 0:
        say(-2)
    otherwise:
        say(i)
give 0
