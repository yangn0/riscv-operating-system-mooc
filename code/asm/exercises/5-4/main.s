	.text			# Define beginning of text section
	.global	_start		# Define entry _start

_start:
	li t0, 0x87654321
    li t2, 0x0000ffff
    and t1, t0, t2
    srli t2, t0, 16


stop:
	j stop			# Infinite loop to stop execution

	.end			# End of file
