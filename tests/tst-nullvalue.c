#ifdef HAVE_CONFIG_H
#  include <config.h>
#endif

#include <stdbool.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "libeconf.h"

/* Test case:
 * A key line without '=' has no value (value == NULL). The converting
 * getters must report ECONF_KEY_HAS_NULL_VALUE instead of passing NULL to
 * strtol()/strtoll()/strtoul()/strtoull()/strtof()/strtod()/strdup().
 */

static int
check_err (const char *name, econf_err error)
{
  if (error != ECONF_KEY_HAS_NULL_VALUE)
    {
      fprintf (stderr, "ERROR: %s returned %d (%s), expected ECONF_KEY_HAS_NULL_VALUE\n",
               name, error, econf_errString(error));
      return 1;
    }
  printf ("Ok: %s -> ECONF_KEY_HAS_NULL_VALUE\n", name);
  return 0;
}

int
main(void)
{
  econf_file *key_file = NULL;
  econf_err error;
  int retval = 0;

  error = econf_readFile (&key_file, TESTSDIR"tst-nullvalue-data/bare.conf", "=", "#");
  if (error || key_file == NULL)
    {
      fprintf (stderr, "ERROR: couldn't read bare.conf: %s\n", econf_errString(error));
      return 1;
    }

  char *str = (char *) 1;
  if (econf_getStringValue (key_file, NULL, "barekey", &str) != ECONF_SUCCESS || str != NULL)
    {
      fprintf (stderr, "ERROR: expected ECONF_SUCCESS with NULL string for barekey\n");
      retval = 1;
    }

  int32_t i32 = 0;
  int64_t i64 = 0;
  uint32_t u32 = 0;
  uint64_t u64 = 0;
  float f = 0;
  double d = 0;
  bool b = false;

  retval |= check_err ("econf_getIntValue", econf_getIntValue (key_file, NULL, "barekey", &i32));
  retval |= check_err ("econf_getInt64Value", econf_getInt64Value (key_file, NULL, "barekey", &i64));
  retval |= check_err ("econf_getUIntValue", econf_getUIntValue (key_file, NULL, "barekey", &u32));
  retval |= check_err ("econf_getUInt64Value", econf_getUInt64Value (key_file, NULL, "barekey", &u64));
  retval |= check_err ("econf_getFloatValue", econf_getFloatValue (key_file, NULL, "barekey", &f));
  retval |= check_err ("econf_getDoubleValue", econf_getDoubleValue (key_file, NULL, "barekey", &d));
  retval |= check_err ("econf_getBoolValue", econf_getBoolValue (key_file, NULL, "barekey", &b));

  econf_free (key_file);
  return retval;
}
