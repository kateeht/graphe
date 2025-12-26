
bin/main.ex : obj/main.o obj/image.o obj/pixel.o obj/comparaison.o
	mkdir -p bin
	g++ -std=c++11 obj/main.o obj/image.o obj/pixel.o obj/comparaison.o -o bin/main.ex

obj/pixel.o : src/Pixel.cpp src/Pixel.h
	mkdir -p obj
	g++  -std=c++11 -Wall -c src/Pixel.cpp -o obj/pixel.o

obj/image.o : src/Image.cpp src/Image.h src/Pixel.h
	mkdir -p obj
	g++   -std=c++11 -Wall -c src/Image.cpp -o obj/image.o

obj/comparaison.o : src/Comparaison.cpp src/Comparaison.h src/Image.h src/Pixel.h
	mkdir -p obj
	g++ -std=c++11 -Wall -c src/Comparaison.cpp -o obj/comparaison.o

obj/main.o : src/main.cpp src/Image.h src/Pixel.h
	mkdir -p obj
	g++  -std=c++11 -Wall -c src/main.cpp -o obj/main.o

clean :
	rm -rf bin/* obj/*

veryclean : clean 
	rm -f *.ex
