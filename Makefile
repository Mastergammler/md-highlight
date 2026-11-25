default: build

.PHONEY: run
run: build
	#.build/mdhigh testfiles/lists.md
	#.build/mdhigh testfiles/short.md
	.build/mdhigh 'wiki/tickets/⮜ 001 ⮞  Basic Colorings.md'
	#.build/mdhigh testfiles/blocks.md
	#.build/mdhigh testfiles/links.md

build:
	ninja .build/mdhigh 

debug: 
	gdb --args .build/mdhigh testfiles/basic.md



