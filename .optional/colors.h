#define switch(o) cout << GREEN; switch(o)
#define domain_error(x) domain_error(RED+x+NOCOL); cout << NOCOL
#define break cout << NOCOL;break

const std::string RED = "\x1b[31m";
const std::string GREEN = "\x1b[32m";
const std::string NOCOL = "\x1b[0m";