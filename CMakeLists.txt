cmake_minimum_required(VERSION 4.2)
project(untitled1 C)

set(CMAKE_C_STANDARD 11)

add_executable(untitled1 main.c
        Knuth-Morris-Pratt.c
        Forward-Dawg-Matching.c
        Shift-Or.c
        Not-So-Naive.c
        String-Matching-on-Ordered-Alphabets.c
        Horspool.c
        Turbo-BM.c
        Quick-Search.c
        Smith.c
        Tuned-Boyer-Moore.c
        Zhu-Takaoka.c
        Berry-Ravindran.c
        Raita.c
        Apostolico-Giancarlo.c
        Reverse-Colussi.c
        Reverse-Factor.c
        Turbo-Reverse-Factor.c
        Backward-Oracle-Matching.c
        Backward-Nondeterministic-Dawg-Matching.c
        Colussi.c
        "Galil-Giancarlo .c")
