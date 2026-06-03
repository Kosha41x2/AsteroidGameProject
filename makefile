all: bin/main

obj/%.o: src/%.cpp include/Config.h
	g++ -c -o $@ $< -I./include

bin/main: obj/main.o obj/PoliReg.o obj/Punto2D.o obj/Asteroide.o obj/Projectile.o obj/Pintar.o obj/GameInteractions.o lib/libraylib.a
	g++ -o $@ $^ -L./lib -lraylib

.PHONY: clear
clear:
	-rm -rf bin/* obj/*