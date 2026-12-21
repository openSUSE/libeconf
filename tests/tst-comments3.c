#ifdef HAVE_CONFIG_H
#  include <config.h>
#endif

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "libeconf.h"

/* Test case:

   Regression test for a NULL pointer passed to strchr() while scanning
   for comment characters. If more than one comment character is defined
   and a comment follows a value, the scan used to continue with a NULL
   cursor after the first character was not found anymore.

*/

static int
check_key(econf_file *key_file, const char *key, const char *expected_val)
{
  char *val = NULL;
  econf_err error = econf_getStringValue(key_file, "", key, &val);

  if (error || val == NULL)
    {
      fprintf(stderr, "ERROR: %s returns nothing! (%s)\n", key,
	      econf_errString(error));
      return 1;
    }
  if (strcmp(val, expected_val) != 0)
    {
      fprintf(stderr, "ERROR: %s is not \"%s\", got [%s]\n", key,
	      expected_val, val);
      free(val);
      return 1;
    }

  printf("Ok: %s=%s\n", key, val);
  free(val);
  return 0;
}

int
main(void)
{
  econf_file *key_file = NULL;
  int retval = 0;
  econf_err error;

  /* two different comment characters */
  error = econf_readFile(&key_file, TESTSDIR"tst-comments3-data/multi.conf",
			 "=", "#;");
  if (error)
    {
      fprintf(stderr, "ERROR: econf_readFile: %s\n", econf_errString(error));
      return 1;
    }

  if (check_key(key_file, "key1", "value1") != 0)
    retval = 1;
  if (check_key(key_file, "key2", "value2") != 0)
    retval = 1;
  if (check_key(key_file, "key3", "value3") != 0)
    retval = 1;

  econf_free(key_file);

  return retval;
}
