/* Our own writing. nobj-refused: __builtin_frame_address of a level */
unsigned long depth(void) { return (unsigned long)__builtin_frame_address(1); }
