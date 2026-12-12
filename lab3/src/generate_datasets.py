import os
import random


n = int(input("Number of values: "))
s = int(input("input seed:"))

os.makedirs("datasets", exist_ok=True)
random.seed(s)

with open(f"datasets/random_{n}.txt", "w") as file:
    for _ in range(n):
        file.write(f"{random.randint(0, 10000000)}\n")

with open(f"datasets/sorted_{n}.txt", "w") as file:
    for value in range(n):
        file.write(f"{value}\n")

with open(f"datasets/reverse_{n}.txt", "w") as file:
    for value in range(n, 0, -1):
        file.write(f"{value}\n")

print(f"Created 3 datasets with {n} values each.")