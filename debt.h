#ifndef debt_h
#define debt_h
#define NAME_LEN 30

struct debt{
	char company[NAME_LEN+1];
	double balance;
	double minimum;
	double interest_rate;
	struct debt *next;
}; // struct representing a node in the linked list, with each node having company info


struct debt *add_to_list(struct debt *list);
struct debt *delete_first(struct debt *list);
void search_list(struct debt *list);
void print_list(struct debt *list);
void clear_list(struct debt *list);

#endif // debt_h