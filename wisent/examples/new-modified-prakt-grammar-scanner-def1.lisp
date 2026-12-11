(in-package 'scanner-generator) 

(compile-scanner  
  (scan-symdef
    '((|:=| . (and #\: #\=))
      ; ( <Scannerterminal> . <Definition> )
      (#\: . #\:) (#\, . #\,) (#\( . #\() (#\) . #\))
      (#\_ . #\_) (#\# . #\#) (#\< . #\<) (#\> . #\>)
      (#\[ . #\[) (#\] . #\]) (#\; . #\;) 
      (dp-f . (and #\: (* #\ ) #\f))  
      (digit . (range #\0 #\9))
      (number . (or #\0 (and (range #\1 #\9) (* digit))))
      (letter . (or (range #\a #\z) (range #\A #\Z))) 
      (letter_or_digit . (or letter digit)) 
      (name . (and letter_or_digit 
                   (* (or letter_or_digit 
                          (and (or #\- #\_) letter_or_digit)
                      )
                   ) 
                   (? (set (#\% #\$)))
              )
      )
      (special-char1 . (set (#\! #\@ #\^ #\& #\+ #\- #\* #\? #\~ #\/ #\` #\< #\> #\. #\= #\\ #\|)))
      (special-char2 . (set (#\! #\@ #\^ #\& #\+ #\- #\* #\? #\~ #\/ #\` #\< #\> #\. #\= #\_ #\# #\$)))
      (operator . (and special-char1 
                       (or (and (* (or letter special-char2))
                                (or digit special-char2)
                           )
                           (? (or digit special-char2))
                       )
                  ) 
      )
      (ignore . (or (+ (set (#\newline #\  #\tab)))
                    (and #\% (* (not-set (#\newline))) #\newline)
                )
     ) 
    ) 
   '(digit letter letter_or_digit special-char1 special-char2)
    ; Liste der Hilfsdefinitionen
  )
  :scanner-name 'modified-prakt-grammar-scan 
  :talk t
  :write-to #-kcl #P"new-modified-prakt-grammar-scanner.lisp"
            #+kcl #P"new-modified-prakt-grammar-scanner.lsp"  
)

; neue Scannerdefinitionsdatei, die die neuen features des Scannergenerators benutzt
