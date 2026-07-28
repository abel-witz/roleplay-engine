build:
	g++ -pthread -o app src/glad.c src/*.cpp src/game/*.cpp src/input/*.cpp src/graphics/*.cpp -Iinclude -lglfw -lGL

run:
	./app

clean:
	rm app
