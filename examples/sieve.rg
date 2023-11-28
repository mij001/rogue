# a buffer from mmap, handed back by defer on the way out
fn primes_below(limit: int) -> int:
    var flags: ptr = alloc(limit)
    defer free(flags, limit)

    walk i over (limit):
        flags[i] = 1

    var d: int = 2
    loop d * d < limit:
        when flags[d] == 1:
            var m: int = d * d
            loop m < limit:
                flags[m] = 0
                m = m + d
        d = d + 1

    var count: int = 0
    walk i over (2, limit):
        when flags[i] == 1:
            count = count + 1
            say(i)
    give count

say(primes_below(30))
give 0
