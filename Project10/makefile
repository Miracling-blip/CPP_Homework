m.exe:Gui.o main.o Game.o Item.o Animal.o Grass.o Predator.o Tiger.o Wolf.o Rabbit.o Hunter.o Shooter.o Boomer.o
	g++ -g Gui.o main.o Game.o Item.o Animal.o Grass.o Predator.o Tiger.o Wolf.o Rabbit.o Hunter.o Shooter.o Boomer.o -o m.exe -lncurses

main.o:Game.h Gui.h main.C
	g++ -c -g main.C -o main.o

Game.o:Game.h Gui.h Item.h Rabbit.h Grass.h Tiger.h Wolf.h Hunter.h Shooter.h Boomer.h Game.C
	g++ -c -g Game.C -o Game.o

Gui.o:Gui.h Gui.C
	g++ -c -g Gui.C -o Gui.o

Item.o:Item.h Item.C
	g++ -c -g Item.C -o Item.o

Animal.o:Animal.h Item.h Animal.C
	g++ -c -g Animal.C -o Animal.o

Grass.o:Grass.h Item.h Game.h Grass.C
	g++ -c -g Grass.C -o Grass.o

Predator.o:Predator.h Animal.h Item.h Predator.C
	g++ -c -g Predator.C -o Predator.o

Tiger.o:Tiger.h Predator.h Animal.h Item.h Game.h Tiger.C
	g++ -c -g Tiger.C -o Tiger.o

Wolf.o:Wolf.h Predator.h Animal.h Item.h Game.h Wolf.C
	g++ -c -g Wolf.C -o Wolf.o

Rabbit.o:Rabbit.h Animal.h Item.h Game.h Rabbit.C
	g++ -c -g Rabbit.C -o Rabbit.o

Hunter.o:Hunter.h Item.h Hunter.C
	g++ -c -g Hunter.C -o Hunter.o

Shooter.o:Shooter.h Hunter.h Item.h Game.h Shooter.C
	g++ -c -g Shooter.C -o Shooter.o

Boomer.o:Boomer.h Hunter.h Item.h Game.h Boomer.C
	g++ -c -g Boomer.C -o Boomer.o

clean:
	rm -f *.o *.exe
