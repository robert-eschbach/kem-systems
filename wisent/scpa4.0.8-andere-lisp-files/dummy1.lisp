(in-package 'scanner-generator) 
(setq *sc-des 
    '(or (and #\a (? (and (* (every)) #\x)) (erg1 a-seq))
         (and #\b (* (every)) #\y (erg1 b-seq))
         ;(and #\c (* #\d) #\c (erg1 c-seq))
     )
)
 
