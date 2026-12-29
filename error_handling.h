#ifndef ERROR_HANDLING_H
#define ERROR_HANDLING_H

/* Error Handling */
enum error_number {
	NOERR,
	SID,
	IDNF,
	NEIGHNF,
	NID,
	IDEXISTS,
	PRTSET,
	DUPID,
	HICYC
};

struct error_msg {
	enum error_number code;
	char *error_text;
};

static const struct error_msg errors[] = {
	{SID, "\nERROR: same ids, Not Allowed"},
	{IDNF, "id Not Found"},
	{NEIGHNF, "no neighboring device found"},
	{NID, "\nERROR: id can't be negative"},
	{IDEXISTS, "id already exists"},
	{PRTSET, "\nERROR: parent is already set"},
	{DUPID, "\nERROR: duplicate id, not allowed"},
	{HICYC, "\nERROR: hierarchy cycle detected"}
};

void my_perror(enum error_number error_num);

#endif
