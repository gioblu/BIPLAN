all:
	$(info BIPLAN compilation started!)
	g++ -I. -I ../../../src -std=c++17 biplan.cpp -o biplan -lm -g
fast:
	$(info BIPLAN compilation started! (target: fast))
	g++ -I. -I ../../../src -std=c++17 biplan.cpp -o biplan -lm -O3 -DBIP_FAST -march=native -mtune=native -DBIP_DISPATCH_TABLE -flto -DNDEBUG -fno-exceptions
compact:
	$(info BIPLAN compilation started! (target: compact))
	g++ -I. -I ../../../src -std=c++17 biplan.cpp -o biplan -lm -Os -ffunction-sections -fdata-sections -Wl,-dead_strip -Wl,-S
install:
	rm -rf /usr/local/BIPLAN
	cp -R ../../../src/utils/libraries/ /usr/local/BIPLAN
	cp -R ../../../src/interfaces/ /usr/local/BIPLAN
	cp biplan /usr/local/bin
	@echo "biplan installation completed, digit biplan -h to learn more. Have fun!"
clean:
	rm biplan
	rm -rf /usr/local/bin/biplan