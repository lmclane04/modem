
To make a sound

`clang++ -std=c++17 -O2 -o sender sender.cc`
`./sender | play -q -t raw -r 48000 -e signed -b 16 -c 1 -`

To listen

`clang++ -std=c++17 -O2 -o listener listener.cc`
`rec -q -t raw -r 48000 -e signed -b 16 -c 1 - | ./listener`

