#!/bin/bash
set -e

for f in main brute gen; do
    g++ -std=c++17 -O2 "$f.cpp" -o "$f"
done

for ((i=1;i<=${1:-1000};i++)); do
    ./gen "$i" > input.txt
    timeout 2s ./main < input.txt > main.out
    timeout 2s ./brute < input.txt > brute.out

    if ! diff -wB main.out brute.out > /dev/null; then
        echo "WA seed=$i"
        cat input.txt
        echo 'main:'; cat main.out
        echo 'brute:'; cat brute.out
        exit 1
    fi

    echo "OK $i"
done

//執行方式
bash stress.sh
//對拍10000次
bash stress.sh 10000