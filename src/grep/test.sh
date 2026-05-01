#!/bin/bash

COUNTER_SUCCESS=0
COUNTER_FAIL=0
DIFF_RES=""
echo "" > log.txt

for var in -i -v -c -l -n -h -s
do
    for var2 in -i -v -c -l -n -h -s
  do
    for var3 in -i -v -c -l -n -h -s
    do
    if [ $var != $var2 ] && [ $var2 != $var3 ] && [ $var != $var3 ]
        then
        TEST="-e options -e include s21_grep.c s21_grep.h $var $var2 $var3"
          echo "$TEST"
          ./s21_grep $TEST > s21_grep.txt
          grep $TEST > grep.txt
          DIFF_RES="$(diff -s s21_grep.txt grep.txt)"
          if [ "$DIFF_RES" == "Files s21_grep.txt and grep.txt are identical" ]
            then
              (( COUNTER_SUCCESS++ ))
            else
              echo "$TEST" >> log.txt
              (( COUNTER_FAIL++ ))
          fi
          rm s21_grep.txt grep.txt
    fi
    done
  done
done

echo "SUCCESS: $COUNTER_SUCCESS"
echo "FAIL: $COUNTER_FAIL"