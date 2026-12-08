default: build

.PHONEY: run
run: build
	#.build/mdhigh testfiles/lists.md
	#.build/mdhigh testfiles/short.md
	#.build/mdhigh 'wiki/tickets/⮜ 001 ⮞  Basic Colorings.md'
	#.build/mdhigh testfiles/blocks.md
	#.build/mdhigh testfiles/links.md
	#.build/mdhigh testfiles/basic.md
	#.build/mdhigh testfiles/hughe.md
	#.build/mdhigh testfiles/newquote.md
	.build/mdhigh testfiles/blockout.md
	#.build/mdhigh testfiles/bigfile.md

build:
	ninja .build/mdhigh 

lib:
	ninja .build/mdhl.so

lib-mac:
	ninja .build/mdhl.dylib

debug: 
	#gdb --args .build/mdhigh testfiles/basic.md
	gdb --args .build/mdhigh 'wiki/tickets/⮜ 001 ⮞  Basic Colorings.md'




