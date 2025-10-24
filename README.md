My first IZP project in the 1st semester at FIT VUT

# Functionality:
---
This simple program finds strings in the given document that match with given prefix.

If there is only 1 match, program will return this string

If there is more than 1 match, program will return possible next letters in alphabetical order.

If there is a full match (prefix = city) and part-match(prefix is shorter than city), program will return full matched string and possible next letters of part-matched cities.

If there is no matched strings at all, program will return "Not found".

Program is case-insensitive.

There are some tests in tests folder which you can run this way:
1) sh test.sh
2) chmod u+x test_keyfilter.sh
    /test_keyfilter.sh

There are also 2 txt documents for your manual tests in src folder. I'll describe how you can test program yourself below.
____

# USAGE:
---
```
gcc -std=c11 -Wall -Wextra -Werror keyfilter.c -o keyfilter
```
---
```
./keyfilter [prefix] <[text_file.txt]
```
---
prefix - first n letters of the string you want to find
text_file.txt - file name you want to search prefix in
___

# Example:
___
Given document (2.txt) contains such cities "Brno, Praha, Vienna, Bratislava, York, Yorktown".
Prefix is "br".

./keyfilter br <2.txt
*OUTPUT* - Enable: AN (*br*No, *br*Atislava)

./keyfilter brno <2.txt
*OUTPUT* - Found: BRNO

./keyfilter York <2.txt
*OUTPUT* - Found: YORK (*YORK*, *york*Town)
          Enable: T

./keyfilter New York <2.txt
*OUTPUT* - Not found
