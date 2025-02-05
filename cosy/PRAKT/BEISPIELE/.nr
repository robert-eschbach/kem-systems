

                   *          NEW_RULES         *


                   The input of a new set of rules can  be  entered
                   from both terminal and file.

                   COMMANDS :  NR:<integer>       (== NR:<integer>\CR)

                               NR:<integer>\CR    (reads <integer>
                                                   'current_rules')

                               NR:<integer>\RT    (reads <integer>
                                                   'rules_to_reduce')

                   If one of these commands is entered by  terminal
                   COSY will ask for the rules by  'left_side:' and
                   'right_side:'.

                   Otherwise if it is entered by  file  (RF)  then
                   the following seperators have to be used:
                   '\'  :  to seperate left and right side of  a
                             rule
                   ';'  :  to seperate rules

                   The input of rules will cause an  error  advice
                   if the rules  are  not  admissible with  regard
                   to the chosen alphabet (NA).
