

                   *     COMPLETION_STRATEGY    *

                   Aside from the standard Knuth-Bendix-algorithm
                   (KBS)  there  is also a modified version (KBM)
                   available.

                   While  KBS  is a multiple-step method KBM is a
                   single-step method in  such  a  way  that  the
                   critical pairs are generated step by step.

                   KBM differs also from KBS as far as the set of
                   rules is 'minimized' at the beginning  and  as
                   soon as a new rule is  inserted, so that every
                   rule is kept in reduced  form  relative to all
                   other rules.

                   If CS:KBS is chosen then  there  is  also  the
                   possibility to 'minimize' the set of rules  at
                   the beginning and  after  each  iteration step
                   by switching the flag MR (minimize_rules) on.

                   If the flag SR (sort_rules) is switched on the
                   set of rules is sorted  at  the  beginning  of
                   each completion run using the following keys:
                   1. the rules with the smallest left sides  are
                      prefered.
                   2. the  rules   with  the  largest  difference
                      between left and right side are prefered.

                   COMMANDS :      CS:<cs_name>

                                   MR             switches MR on
                                  -MR             switches MR off

                                   SR             switches SR on
                                  -SR             switches SR off

                   <cs_name>:      KBS      Knuth-Bendix_standard
                                   KBM      Knuth-Bendix_modified
                                   ALL      all available comple-
                                            tion_strategies

                   DEFAULTS :      CS:KBM
                                  -MR
                                  -SR
