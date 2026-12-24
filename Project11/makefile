CXX = g++
CXXFLAGS = -std=c++11 -Wall -Wextra -g
LDLIBS = -lncurses

OBJS = main.o Game.o Gui.o Item.o Weapon.o Tank.o MyTank.o LightTank.o NormalTank.o HeavyTank.o Bomber.o Bullet.o Rocket.o Mine.o Obstacle.o BloodPack.o

tank: $(OBJS)
	$(CXX) $(CXXFLAGS) -o tank $(OBJS) $(LDLIBS)

main.o: main.C Game.h Gui.h Item.h Tank.h Weapon.h
	$(CXX) $(CXXFLAGS) -c main.C

Game.o: Game.C Game.h Gui.h Item.h Tank.h Weapon.h MyTank.h Obstacle.h BloodPack.h Bomber.h
	$(CXX) $(CXXFLAGS) -c Game.C

Gui.o: Gui.C Gui.h
	$(CXX) $(CXXFLAGS) -c Gui.C

Item.o: Item.C Item.h
	$(CXX) $(CXXFLAGS) -c Item.C

Weapon.o: Weapon.C Weapon.h Item.h
	$(CXX) $(CXXFLAGS) -c Weapon.C

Tank.o: Tank.C Tank.h Item.h Weapon.h Game.h
	$(CXX) $(CXXFLAGS) -c Tank.C

MyTank.o: MyTank.C MyTank.h Tank.h Item.h Weapon.h
	$(CXX) $(CXXFLAGS) -c MyTank.C

LightTank.o: LightTank.C LightTank.h Tank.h Item.h Weapon.h Game.h
	$(CXX) $(CXXFLAGS) -c LightTank.C

NormalTank.o: NormalTank.C NormalTank.h Tank.h Item.h Weapon.h Game.h
	$(CXX) $(CXXFLAGS) -c NormalTank.C

HeavyTank.o: HeavyTank.C HeavyTank.h Tank.h Item.h Weapon.h Game.h
	$(CXX) $(CXXFLAGS) -c HeavyTank.C

Bomber.o: Bomber.C Bomber.h Tank.h Item.h Weapon.h Game.h
	$(CXX) $(CXXFLAGS) -c Bomber.C

Bullet.o: Bullet.C Bullet.h Weapon.h Item.h
	$(CXX) $(CXXFLAGS) -c Bullet.C

Rocket.o: Rocket.C Rocket.h Weapon.h Item.h Game.h
	$(CXX) $(CXXFLAGS) -c Rocket.C

Mine.o: Mine.C Mine.h Weapon.h Item.h Game.h
	$(CXX) $(CXXFLAGS) -c Mine.C

Obstacle.o: Obstacle.C Obstacle.h Item.h Game.h
	$(CXX) $(CXXFLAGS) -c Obstacle.C

BloodPack.o: BloodPack.C BloodPack.h Item.h Game.h
	$(CXX) $(CXXFLAGS) -c BloodPack.C

clean:
	rm -f *.o tank

.PHONY: clean
