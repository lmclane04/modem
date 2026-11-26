
Hello! this is my creative project for CS144: Computer Networking.

This program is a modem that you can run on your macbook (or with your friends macbook)

Before running anything, you must install the soxlibrary using `brew install sox`

Run `make listen` in one terminal and `make send` in the other.

In the `make send` terminal, you can write a message. The sender.cc program should convert the bytes you wrote into sounds that come out of your laptop speaker. 

listener.cc will be listening for these sounds, decoding the original message, and writing it into the `make listen` terminal. If nothing pops up in `make listen` terminal, try turning up your laptop volume and sending another message. If that doesn't work then im sorry my modem has failed you :(

Thanks to
- https://www.youtube.com/watch?v=ogJB5fiQ9kM (intro to FSK)
- https://www.youtube.com/watch?v=9DYCZzBIa7E (Goertzel's Algorithm)
- https://en.wikipedia.org/wiki/Goertzel_algorithm (Goertzel's Algorithm equivalent to DFT derivation)
