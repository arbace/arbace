"""goi-nil-unsafe-1223: decimal's C objects seen by the exit's cycle collection: the program printed, then ended with status 1."""
import decimal

print(decimal.Decimal("1.1") * 3)
