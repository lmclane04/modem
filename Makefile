all:
	clang++ -std=c++17 -O2 -o sender sender.cc
	clang++ -std=c++17 -O2 -o listener listener.cc

listen:
	rec -q -t raw -r 48000 -e signed -b 16 -c 1 - | ./listener

sender: 
	./sender | play -q -t raw -r 48000 -e signed -b 16 -c 1 -

clean:
	rm listener sender