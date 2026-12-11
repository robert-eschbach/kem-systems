(in-package 'scanner-generator) 
(setq *sc-des 
    '(or (and (* #\a) (erg1 a-seq))
         (and (* #\b) (erg1 b-seq))
         (and (* (and #\a #\b)) (erg1 ab-seq)) 
     )
)
 
