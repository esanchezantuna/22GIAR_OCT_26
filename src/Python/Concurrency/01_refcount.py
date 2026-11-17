import sys

a = []
b = a

print(id(a))
print(id(b))

print(sys.getrefcount(a))

b = 3

print(sys.getrefcount(a))