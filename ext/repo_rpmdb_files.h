#include <dirent.h>

struct rpmdbstate {
  Pool *pool;
  char *rootdir;

  RpmHead *rpmhead;	/* header storage space */
  unsigned int rpmheadsize;

  int dbenvopened;	/* database environment opened */
  int dbpath_allocated;	/* do we need to free the path? */
  const char *dbpath;	/* path to the database */
};

static void
closedbenv(struct rpmdbstate *state)
{
	state->dbenvopened = 0;
}

static int
opendbenv(struct rpmdbstate *state)
{
  state->dbpath = "/usr/lib/sysimage/rpm-headers";
  return 1;
}

static int
stat_database(struct rpmdbstate *state, struct stat *statbuf)
{
  if (stat(state->dbpath, statbuf))
  {
        pool_error(state->pool, -1, "%s: %s", state->dbpath, strerror(errno));
	return -1;
  }
  return 0;
}
