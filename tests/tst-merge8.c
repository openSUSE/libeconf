#ifdef HAVE_CONFIG_H
#  include <config.h>
#endif

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "libeconf.h"

/* Test case:
 * Merge two independently parsed files that contain repeated [group]
 * sections. econf_mergeFiles() sized its file_entry array from
 * (usr_file->length + etc_file->length) only, but appended entries more
 * than once, writing past that allocation (AddressSanitizer
 * heap-buffer-overflow in merge_existing_groups()).
 */

int
main(void)
{
  econf_file *key_file_usr = NULL, *key_file_etc = NULL, *key_file_m = NULL;
  econf_err error;
  int retval = 0;

  error = econf_readFile (&key_file_usr, TESTSDIR"tst-merge8-data/repeated.conf", "=", "#");
  if (error || key_file_usr == NULL)
    {
      fprintf (stderr, "ERROR: couldn't read repeated.conf (usr): %s\n", econf_errString(error));
      return 1;
    }
  error = econf_readFile (&key_file_etc, TESTSDIR"tst-merge8-data/repeated.conf", "=", "#");
  if (error || key_file_etc == NULL)
    {
      fprintf (stderr, "ERROR: couldn't read repeated.conf (etc): %s\n", econf_errString(error));
      retval = 1;
      goto out;
    }

  error = econf_mergeFiles (&key_file_m, key_file_usr, key_file_etc);
  if (error || key_file_m == NULL)
    {
      fprintf (stderr, "ERROR: error merging configuration files: %s\n", econf_errString(error));
      retval = 1;
      goto out;
    }

  size_t num_groups = 0;
  char **groups = NULL;
  error = econf_getGroups (key_file_m, &num_groups, &groups);
  if (error || groups == NULL || num_groups != 2)
    {
      fprintf (stderr, "ERROR: expected 2 merged groups, got %zu\n", num_groups);
      retval = 1;
    }
  if (groups)
    econf_freeArray (groups);

 out:
  if (key_file_usr)
    econf_free (key_file_usr);
  if (key_file_etc)
    econf_free (key_file_etc);
  if (key_file_m)
    econf_free (key_file_m);

  return retval;
}
