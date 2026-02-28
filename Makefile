CC = g++
CFLAGS = -pthread -Wall

all: producer mapreduce

producer: src/producer.cpp
	$(CC) $(CFLAGS) src/producer.cpp -o producer

mapreduce: src/mapreduce.cpp
	$(CC) $(CFLAGS) src/mapreduce.cpp -o mapreduce

clean:
	rm -f producer mapreduce testpipe
