(in-package 'user)
(provide "fast-p-test")
; inserted and moved here 21.8.92
(format t "loading files for fast-parse")
#+kcl
(unless (find-package 'fast-parser)
  (make-package 'fast-parser)
  (use-package 'fast-parser)
)
; inserted 17.8.92 wegen kcl-Problemen
  
; #+kcl (format t "...")
; inserted 15.8.92
(let (#+lucid (*redefinition-action* nil))
      ; inserted 16.8.92 evtl. wieder rausnehmen
 (mapc #'(lambda (ai)
           #-kcl (load ai :verbose nil)
           #+kcl
           (with-open-file (*standard-output* "/dev/null" :direction :output)
             (load ai)
           )
           ; inserted 23.8.92 wegen kcl-verbose-bug
           (princ ".") (force-output)
         )
         ; reformatted 15.8.92
  '("general-tools" "fast-p-grammar1"
    ; 15.7.92       ; inserted 5.4.1991 changed 14.8.92 war "fast-p-grammar"
    "fast-p-grammar-trans"
    ; 5. & 6.4.1991
    "keyword-functions" "fast-p-grammar-support"
    ; 21.8.92           10.4.1991
    "fast-p" "fast-p-little-patch" "fast-p-little-patch1"
             ; 21.8.92             ; 21.8.92
    "fast-p-grammar-tools"  "fast-p-run"
    ; 15.7.92
    "grammar-reader-scanner"
    ; 5.4.1991
    #-kcl "fast-p-grammar-reader-defs1"
          ; 5.4.1991 reformatted & changed 24.7.92 war fast-p-grammar-reader-defs
    ; inserted 22.8.92
    #+kcl "kcl-fast-p-grammar-reader-defs1"
   ; inserted 22.8.92
    "fast-p-grammar-reader"
    ; 15.7.92
   )
   ; reformatted 31.7.92
   ; the following were removed from the list 21.8.92:
   ; "fast-p-grammar-support-patch1" from 13.8.92 (last version 15.8.92)
   ; "fast-p-patch" from 30.7.92 (last version 12.8.92)
   ; "for-vector-fn-tab" from 24.7.92 (last version 21.8.92)
   ; "val-token-patch" from 21.8.92 (last version 21.8.92)
   ; "environ-patch" from 31.7.92 (last version 19.8.92)
   ; "fast-p-test" from 17.4.1991 (last version 15.7.92)
   ; "keyword-patch" from 14.8.92 (last version 16.8.92)
 )
)
; let neu 24.7.92
; #+kcl (terpri)
; inserted 15.8.92
(format t "done~%loading extensions...")
; inserted 24.7.92
(let (#+lucid (*redefinition-action* nil))
      ; inserted 20.8.92
; changed to comment 15.7.92 uncommented 20.8.92
;   (load "for-vector-fn-tab" :verbose nil) (princ ".") (force-output)
; s.o.
;         ; changed 15.7.92 war little-patch
   #-kcl (load "reducer" :verbose nil) ; (princ ".") (force-output)
         ; inserted 16.7.92            ; ";" inserted 24.7.92
   ; inserted 23.8.92
   #+kcl
   (with-open-file (*standard-output* "/dev/null" :direction :output)
     (load "reducer")
   )
   ; inserted 23.8.92
   #-kcl (load "scpa-run" :verbose nil)
         ; inserted 12.8.92
   ; inserted 23.8.92
   #+kcl
   (with-open-file (*standard-output* "/dev/null" :direction :output)
     (load "scpa-run")
   )
   ; inserted 23.8.92
   ; (load "on-line-patch" :verbose nil)
   ; inserted 20.8.92 changed to comment 21.8.92
   ; (load "fast-patch" :verbose nil)
   ; inserted 21.8.92 changed to comment 21.8.92
   ; (load "scpa-on-line-patch" :verbose nil)
   ; inserted 20.8.92 changed to comment 21.8.92
)
; inserted 1.3.1992
; changed to comment 15.7.92 uncommented 20.8.92
(format t "done~%")
(format t "You are using fast-parse v4.1.1 from 92/08/21.~%")
                                    ; changed 21.8.92 war v4.1 from 92/08/21.~%")
                                    ; changed 21.8.92 war v4.0.10 from 92/08/20.~%")
                                    ; changed 20.8.92 war v4.0.9 from 92/08/17.~%")
                                    ; changed 17.8.92 war v4.0.8 from 92/08/15.~%") 
                                    ; changed 15.8.92 war v4.0.7 from 92/08/14.~%")
                                    ; changed 14.8.92 war v4.0.5 from 92/08/13.~%")
                                    ; changed 13.8.92 war v4.0.4 from 92/08/11.~%")
                                    ; changed 12.8.92 war v4.0.3 from 92/07/31.~%")
                                                ; changed 31.7.92 war 92/07/30
                                                ; changed 30.7.92 war 92/07/24
                                                ; changed 24.7.92 war 92/07/15
                                    ; inserted 30.7.92
                                    ; changed 31.7.92
; changed 15.7.92
; war (format t "You are using fast-parse from 91/05/17 with patches from 92/03/01.~%")
;                                                       ; inserted 1.3.1992
; Later: For more information, type (fast-parser::version-info)")
#-kcl (use-package 'fast-parser)
; #-kcl inserted 17.8.92 wegen kcl-Problemen

; new file-version 17.5.1991
