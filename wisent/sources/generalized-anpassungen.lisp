(in-package 'user)

; Dies ist eine generellere Version von anpassungen.lisp.
; Sie hat allerdings den Nachteil, da"s sie von kcl mal wieder
; nicht vern"unfftig compiliert wird, wenn die optionalen defuns
; in der Datei selbst stehen.

#-lucid
(if (and (fboundp 'cd) (fboundp 'pwd))
  (set-dispatch-macro-character #\# #\P
    #'(lambda (stream subchar arg)
        (declare (ignore subchar arg))
        (pathname (read stream t nil t))
      )
  )
  (load "cd-patch")
)

#+kcl
(unless (fboundp 'quit) (defun quit () (bye)))

#-lucid
(set-dispatch-macro-character #\# #\p (get-dispatch-macro-character #\# #\P))

#-(or kcl lucid)
(unless (and (fboundp 'provide) (fboundp 'require))
  (export '(lisp::*modules* lisp::provide lisp::require) (find-package 'lisp))

  (defvar *modules* nil)

 (defun provide (arg)
  (typecase arg
    (symbol (setq arg (string arg)))
    (string)
    (t (error "require>> ~s is neither a string nor a symbol."))
  )
  (pushnew arg *modules* :test #'string=)
 )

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
)

