import time
from concurrent.futures import ProcessPoolExecutor

def main():
    start_time = time.time()
    with ProcessPoolExecutor() as executor:
        executor.map(fib, [30] * 20)
    duration = time.time() - start_time
    print(f"Computed in {duration} seconds")

def fib(n):
    return n if n < 2 else fib(n - 2) + fib(n - 1)

if __name__ == "__main__":
    main()