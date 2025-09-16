def is_prime(num):
    """检查num是否为素数。"""
    if num <= 1:
        return False
    if num <= 3:
        return True
    if num % 2 == 0 or num % 3 == 0:
        return False
    i = 5
    while i * i <= num:
        if num % i == 0 or num % (i + 2) == 0:
            return False
        i += 6
    return True

def find_primes_4k_plus_3(N):
    """找到并打印前N个形式为4k+3的素数。"""
    count = 0
    k = 0
    primes = []
    
    while count < N:
        p = 4 * k + 3
        if is_prime(p):
            primes.append(p)
            count += 1
        k += 1
    
    return primes

N = 20000
primes = find_primes_4k_plus_3(N)
print("前{}个形式为4k+3的素数是:".format(N), primes)