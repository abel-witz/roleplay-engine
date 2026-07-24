build:
	g++ -std=c++17 -Wall ./src/*.cpp -lm -o app

run:
	./app

clean:
	rm app
