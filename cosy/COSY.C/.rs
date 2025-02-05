

                   *     REDUCTION_STRATEGIES    *


                   The   reduction_strategy   determines   how  to
                   select   an   applicable   rule  to  perform  a
                   reduction step.
                   It is used to 'minimize' the set  of  rules  so
                   that every rule is kept in  reduced  form  with
                   regard to all other rules and also  to  compute
                   the normal forms of  a  critical  pair  if  the
                   normalform_strategy NS=OO is chosen.

                   The    following    reduction_strategies    are
                   available:

                       BF      (brute_force)  the first rule found
                               applicable by a  sequential  search
                               is used

                       LM      (left_most)   the  rule   that   is
                               applicable at the leftmost position
                               is used

                       PA      (parallel)  instead of one  rule  a
                               set of applicable rules that  don't
                               conflict is used;
                               this   set   is  build  by   giving
                               preference to those rules which are
                               applicable at the leftmost position

                       SM      (smallest_match)  from  the  appli-
                               cable rules those with the smallest
                               left side are prefered;
                               if there exists more than  one  the
                               rule with  the  largest  difference
                               between left and right side is used

                       SR      (strongest_reduction)   from    the
                               applicable  rules  those  with  the
                               largest difference between left and
                               right side are prefered;
                               if there exists more than  one  the
                               rule with the smallest left side is
                               used.

                   If two words  are  confluent  they  might  have
                   many common successors so that if one is  found
                   further reductions  are  no  longer  needed  to
                   prove confluence.

                   The   reduction_strategy    step_by_step   (SS)
                   utilizes this property by reducing  always  the
                   larger word  (using the first  applicable  rule
                   found)   and   testing   equality   after  each
                   reduction step.

                   The possibly saved  reduction  steps  by  using
                   this method instead of computing  normal  forms
                   are counted if a reduction_test (s.FL(ags))  is
                   made.

                   The actual  'reduction_strategy'  can  also  be
                   explicitly used to reduce  the  'rules_to_reduce' 
                   by the 'current_rules' or the 'generated_rules'.

                   COMMANDS :     RS:<rs_name>
                                  RR           same as RR\CR
                                  RR\CR        reduce_rules\ 'current_rules' 
                                  RR\GR        reduce_rules\ 'generated_rules'
 
                   <ns_name>:     BF           brute_force
                                  LM           left_most
                                  PA           parallel
                                  SM           smallest_match
                                  SR           strongest_reduction
                                  SS           step_by_step

                   DEFAULT  :     RS:BF
