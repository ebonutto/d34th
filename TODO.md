Pour nous :

[ ] Improved logs
	[X] Big functions
	[ ] process.c file -> 'detected' ?
	[ ] Small functions

[ ] Code
	[ ] Add check for endianness

[ ] Mandatory :

[ ] Obfuscation
	[ ] Determiner une scope

	[ ] Obfuscation structurelle
		[ ] Function names -> strip can remove them
			[ ] Random names
			[ ] Fake names from libc
		[ ] Unaligned functions
		[ ] Swap sections
		[ ] Dynamic symbols
	[ ] Obfuscation du code
		[ ] Control Flow Flattening
		[ ] Dead Code Insertion -> mouaif -> a coupler avec debugger-obfuscator
		[ ] Opaque Predicates
		[ ] Function Splitting
		[ ] Function Inlining
		[ ] Junk Code
		[ ] Instruction Substitution
	[ ] Obfuscation des données
		[ ] String obfuscation -> prio
		[ ] Constant obfuscation
		[ ] Data encoding
		[ ] Data layout transformation

[ ] Anti debugger
	[ ] ptrace
	[ ] ptrace autre truc pareil mais avec des binaires linux plutot qu'une fct.
	[ ] time

[ ] Anti spec	ific process

Bonus :

[ ] Backdoor
	[ ] IWYU + Comments
	[ ] Test on network (not only on local)
	[ ] Server in Go
