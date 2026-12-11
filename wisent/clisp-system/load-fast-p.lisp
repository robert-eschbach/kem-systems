(in-package 'user)
(provide "fast-p-test")

(format t "loading files for fast-parse")

(let (#+lucid (*redefinition-action* nil))
  (mapc #'(lambda (ai)
            (load ai :verbose nil)
	    #-kcl (princ ".") (force-output)
	    )
	'("general-tools" "fast-p-grammar1"
	  "fast-p-grammar-trans"
	  "keyword-functions" "fast-p-grammar-support"
	  "fast-p" "fast-p-little-patch" "fast-p-little-patch1"
	  "fast-p-grammar-tools"  "fast-p-run"
	  #+clisp "/tools/progress/wisent/clisp-system/grammar-reader-scanner.lisp"
	  #-clisp "grammar-reader-scanner"
	  #-kcl "fast-p-grammar-reader-defs1"
	  "fast-p-grammar-reader")))
; let neu 24.7.92

(format t "done~%loading extensions...")
; inserted 24.7.92
(let (#+lucid (*redefinition-action* nil))
  (load "reducer" :verbose nil)		; (princ ".") (force-output)
  (load "scpa-run" :verbose nil)
  )

(format t "done~%")
(format t "You are using fast-parse v4.1.3 from 92/08/24.~%")

#-kcl (use-package 'fast-parser)

