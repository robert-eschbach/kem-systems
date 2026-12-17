(in-package "COMMON-LISP-USER")

(defvar *art-init-directory*
  (make-pathname :name nil :type nil :defaults *load-truename*))

(defun load-art ()
  (load (merge-pathnames "loaders/art-loader.lisp" *art-init-directory*)))

(format t "type '(load-art)' to load ART~%")

;#+:cmu
(progn 
  ;(defparameter *load-binary-pathname-types* *load-object-types*)
  ;(defparameter *load-source-pathname-types* *load-source-types*)
  (defparameter *load-binary-pathname-types* '("fasl" "x86f" "sparcf" "ppcf" "mipsf" "alpha"))
  (defparameter *load-source-pathname-types* '("lisp" "lsp" "cl"))
  (export '(*load-binary-pathname-types* *load-source-pathname-types*)))