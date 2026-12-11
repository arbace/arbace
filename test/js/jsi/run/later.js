// §11.4.4: a construct of a later milestone aborts the run when reached, never when it is only declared: the generator is
// made, its call aborts with JS5's reason.
function* gen() { yield 1; }
print(typeof gen);
gen();
print('not reached');
