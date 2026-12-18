#ifndef ERROR_HANDLING_H
#define ERROR_HANDLING_H

/* Error Handling */
enum error_number {
	NOERR,
	SID,
	IDNF,
	NEIGHNF,
	NID,
	IDEXISTS
};

struct error_msg {
	enum error_number code;
	char *error_text;
};

static const struct error_msg errors[] = {
	{SID, "Same IDs, Not Allowed"},
	{IDNF, "ID Not Found"},
	{NEIGHNF, "Neighboring Device Not Found"},
	{NID, "id can't be negative"},
	{IDEXISTS, "id already exists"}
}; 

void my_perror(enum error_number error_num);

#endif
