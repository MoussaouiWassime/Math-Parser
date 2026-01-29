a.out : Interpreteur.o Arbre.o Noeud.o Pile.o main.o
	g++ Interpreteur.o Arbre.o Noeud.o Pile.o main.o
main.o: main.cpp Interpreteur.h
	g++ -c main.cpp
Interpreteur.o : Interpreteur.h Interpreteur.cpp Arbre.h
	g++ -c Interpreteur.cpp
Arbre.o : Arbre.h Arbre.cpp Noeud.h Pile.h
	g++ -c Arbre.cpp
Pile.o : Pile.cpp Pile.h Noeud.h
	g++ -c Pile.cpp
Noeud.o : Noeud.h Noeud.cpp
	g++ -c Noeud.cpp