(in-package 'user) 

(use-package 'scanner-generator) 

(compile-scanner 
  '(or (and #\' (+ (not-set (#\'))) #\' (erg1 terminal)) 
       (and #\" (+ (not-set (#\"))) #\" (erg1 terminal)) 
       (and (or #\0 (and (range #\1 #\9) (* (range #\0 #\9)))) (erg1 number)) 
       ; changed to comment 7.5.1991
       ; changed 2.5.1991 #\0 is also recognized as a number   
       ; (and (+ (range #\0 #\9)) (erg1 number)) 
       ; inserted 7.5.1991
       (and #\[ (erg1 ekl-auf))
       (and #\] (erg1 ekl-zu))
       (and #\{ (erg1 mkl-auf))
       (and #\} (erg1 mkl-zu))
       (and #\( (erg1 kl-auf))
       (and #\) (erg1 kl-zu))
       (and #\* (erg1 stern)) 
       (and #\+ (erg1 plus))   
       (and #\< (erg1 <))
       (and #\> (erg1 >))
       (and #\: #\: #\= (erg1 -->)) 
       (and #\- #\- #\> (erg1 -->))
       (and #\| (erg1 #\|)) 
       (and (or (and (* (set (#\newline #\  #\tab))) #\; (* (set (#\newline #\  #\tab))))
                (and #\newline (* (set (#\newline #\  #\tab))) #\newline)
            )
            (erg1 #\;)
       )   
       (and (+ (set (#\newline #\  #\tab))) (erg1 ignore))  
       (and #\% (* (not-set (#\newline))) #\newline (erg1 ignore)) 
       (and #\& (+ (not-set (#\  #\newline #\tab))) (erg1 special-nonterminal)) 
       (and (or (range #\a #\z)
                (range #\A #\Z) 
                #\! #\@ #\# #\$ #\^ #\~ #\` #\? #\= #\. #\_
            )
            (* (or (range #\a #\z)
                   (range #\A #\Z)
                   (range #\0 #\9)  
                   #\! #\@ #\# #\$ #\% #\^ #\& #\~ #\` #\? #\. #\= #\_ 
                   (and 
                     (+ (or #\- #\:))
                     (or (range #\a #\z)
                         (range #\A #\Z)
                         (range #\0 #\9)  
                         #\! #\@ #\# #\$ #\% #\^ #\& #\~ #\` #\? #\. #\= #\_ 
                     ) 
                   ) 
               )
            ) 
            (erg1 nonterminal)
       )  
   ) 
   :scanner-name 'grammar-reader-scanner
   :talk t  
   :write-to #P"grammar-reader-scanner.lisp" 
   :package 'fast-parser 
   :provide "grammar-reader-scanner"
)    
