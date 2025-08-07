mov 000 r1
mov 255 r2
cmp r1 r2
jeq 021*
add 001 r1
mov ar r1
jmp 006*
mov 255 r1
mov 000 r2
cmp r1 r2
jeq 042*
sub 001 r1
mov ar r1
jmp 027*