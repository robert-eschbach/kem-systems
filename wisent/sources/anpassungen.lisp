(in-package 'user)

; Es wird davon ausgegangen, da"s auf sun3 unter kcl cd, pwd und quit definiert sind,
; dies jedoch nicht auf sparc gilt.
; For a more general version of anpassungen without these restrictions see 
; generalized-anpassungen.lisp 

#+(and kcl (not sparc))
(set-dispatch-macro-character #\# #\P
  #'(lambda (stream subchar arg)
      (declare (ignore subchar arg))
      (pathname (read stream t nil t))
    )
)
; bringt kcl bei #P"abc" zu verstehen

;#+(and kcl (not sparc))
;(set-dispatch-macro-character #\# #\p (get-dispatch-macro-character #\# #\P))
; changed to comment 23.8.92 (s.u.)
; desgleichen f"ur #p"abc"

#+(and kcl sparc)
(defun quit () (bye))
; inserted 23.8.92

#+(or cmu (and kcl sparc))
(defvar *CD (truename ""))
; inserted 16.8.92

#+(or cmu (and kcl sparc))
(defun cd (str &aux hv)
  (setq hv
      (typecase str
        (string str)
        (symbol (symbol-name str))
        (pathname (namestring str))
        (t (error "~a is not of type (OR PATHNAME STRING SYMBOL)" str))
      )
  )
  (when (not (or (string= hv "") (char= #\/ (char hv (1- (length hv))))))
    (setq hv (concatenate 'string hv "/"))
  )
  (setq *CD
    (truename
      #-kcl (merge-pathnames hv *CD)
      #+kcl (if (or (string= hv "") (not (char= #\/ (char hv 0))))
              (pathname (concatenate 'string (namestring *CD) hv))
              (merge-pathnames hv *CD)
            )
    )
  )
  (setq *default-pathname-defaults* *CD)
  ; eine Alternative w"are:
  ; (setq  *default-pathname-defaults*
  ;   (merge-pathnames *default-pathname-defaults* *CD)
  ; )
  *CD
)
; new version 17.8.92
; inserted 16.8.92

#+(or cmu (and kcl sparc))
(defun pwd () *CD)
; inserted 16.8.92

#+(or cmu (and kcl sparc))
(set-dispatch-macro-character #\# #\P
  #'(lambda (stream subchar arg)
      (declare (ignore subchar arg))
      (merge-pathnames (read stream t nil t) *CD)
    )
)
; inserted 16.8.92

#+(or cmu kcl)
(set-dispatch-macro-character #\# #\p (get-dispatch-macro-character #\# #\P))
; inserted 16.8.92
; changed #+(or cmu (and kcl sparc)) -> #+(or cmu kcl) 23.8.92

#+cmu
(defvar *modules* nil)
; inserted 16.8.92

#+cmu
(defun provide (arg)
  (typecase arg
    (symbol (setq arg (string arg)))
    (string)
    (t (error "require>> ~s is neither a string nor a symbol."))
  )
  (pushnew arg *modules* :test #'string=)
)
; new version 24.8.92
; inserted 16.8.92

#+cmu
(defun require (arg &optional (filename/s nil))
  (typecase arg
    (symbol (setq arg (string arg)))
    (string)
    (t (error "require>> ~s is neither a string nor a symbol."))
  )
  (unless (member arg *modules* :test #'string=)
    (if filename/s
      (if (listp filename/s)
        (dolist (ai filename/s) (load ai))
        (load filename/s)
      )
      (load arg)
    )
  )
)
; new version 24.8.92
; inserted 16.8.92

; provide, require und *modules* sind unter cmu zwar im COMMON-LISP package
; pr"asent, aber ohne Funktionalit"at.

#|
; ab hier kommen clisp "Anderungen!!!
#+clisp
(setq SYSTEM::*SOURCE-FILE-TYPES* '(#".lisp"))

#+clisp
(use-package 'clos)

#+clisp
(defmacro defsubst (name &rest definition)
  `(progn
     (proclaim '(inline ,name))
     (defun ,name ,@definition)))

#+clisp
(export '(defsubst))

#+clisp
(defun pwd ()
  (cd))

#+clisp
(defun string-append (&rest args)
  (format nil "~{~a~}" args))

#+clisp
(set-dispatch-macro-character #\# #\P
    #'(lambda (stream subchar arg)
        (declare (ignore subchar arg))
        `(quote ,(pathname (read stream t nil t)))))
|#