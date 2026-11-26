all: listener sender

listener: listener.cc modem.hh
	clang++ -std=c++17 -O2 -o listener listener.cc

sender: sender.cc modem.hh
	clang++ -std=c++17 -O2 -o sender sender.cc


listen: listener
	rec -q -t raw -r 48000 -e signed -b 16 -c 1 - | ./listener

send: sender
	./sender | play -q -t raw -r 48000 -e signed -b 16 -c 1 -

clean:
	rm -f listener sender