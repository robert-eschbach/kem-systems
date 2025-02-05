

extern void PASCAL_MAIN(int argc, char **argv);

extern long *P_addset(register long int *s, unsigned int ch);

extern long *P_addsetr(register long int *s, unsigned int ch1, unsigned int ch2);

extern int P_setequal(register long int *s1, register long int *s2);

extern long *P_setcpy(register long int *d, register long int *s);

extern void P_readlnpaoc(FILE *f, char *s, int len);

extern int P_eof(FILE *f);

extern long *P_setunion(register long int *d, register long int *s1, register long int *s2);

extern long *P_expset(register long int *d, register long int s);

extern int P_inset(unsigned int ch, register long int *s);

extern long *P_remset(register long int *s, unsigned int ch);

extern long *P_setdiff(register long int *d, register long int *s1, register long int *s2);









extern int _EscIO(int code);
