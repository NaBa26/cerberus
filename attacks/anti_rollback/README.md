# Steps of execution:

## We would test this feature in 2 ways:
1. Without security counter
2. With security counter

This would let us know the behavior of the bootloader in both the scenarios, as usually in production grade applications
it would be with security counter, not just generic integer check.

### Without security counter

> 1. I would build with version 3.1.0 first, and flash to check whether everything works fine or not.
> 2. After this, I would build versions 3.1.1, 2.0.9 and 3.1.0+0. The last one is a special case, where the initial
> version had a version tweak of 1.
> 3. This special check would verify if the integer based matching goes up until the tweak, or just patch level only.


### With security counter