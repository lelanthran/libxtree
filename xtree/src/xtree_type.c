#include <stdio.h>

#include "xtree_type.h"



/* *****************************************************************************
   Types

  We maintain an internal table of type records. Each type will have a name, a
class of type (number, string, datetime, object, array, enum. Maybe even a
reference?) and optional default.

  How will this look? Defining types uses a `type` keyword.
    // A string (default is "", not null)
    type string id_t

    // A date, composite object
    type date_t {
      number YYYY,
      number MM,
      number DD,
      number hh,
      number mm,
      number ss,
      number offs_hh, // Also used for timezone
      number offs_mm, // Also used for timezone
    }

    // An enum of days of week, with a default.
    type enum day_t { Mon, Tue, Wed, Thu, Fri, Sat, Sun } = Sun;

  Usage is by way of variable names, optional (top-level JSON, for example, may
not have a named object).
    {
      string: question;
      optional string: response;
    }

 */
