(in-package 'fast-parser)

(require "fast-p-grammar-support")
; moved here 21.8.92

(provide "scpa-reducer")

(export '(optimize-grammar-parse-tab))
; inserted 30.7.92

(defvar *red-h-tab (make-hash-table :test #'equal))

(defun ess-diff (stat1 stat2 stat-list 
                 &optional (r1 (cdr (assoc stat1 stat-list :test #'equal)))
                           (r2 (cdr (assoc stat2 stat-list :test #'equal)))
                )
  (multiple-value-bind (diff found)
    (gethash (cons stat1 stat2) *red-h-tab)
    (if found diff
      (progn
        (setf (gethash (cons stat1 stat2) *red-h-tab) nil)
        (setf (gethash (cons stat2 stat1) *red-h-tab) nil)
        (when (act-seq-diff? r1 r2 stat-list)
          (setf (gethash (cons stat1 stat2) *red-h-tab) t)
          (setf (gethash (cons stat2 stat1) *red-h-tab) t)
        ) 
      )
    ) 
  ) 
)
; new version 18.7.92

(defun act-seq-diff? (r1 r2 stat-list)
  (loop
    (unless r1 (return r2))
    (unless r2 (return t))
    (when (act-diff? (pop r1) (pop r2) stat-list) (return t))
  )
)
; new version 18.7.92
   
(defun act-diff? (act1 act2 stat-list)
  (or (/= (length act1) (length act2))
      (case (length act1)
        (2 (or (not (equal (car act1) (car act2)))
               (if (equal (second act1) (second act2)) nil
                 (ess-diff (second act1) (second act2) stat-list)
               )
           ) 
        )
        (3 (or (not (equal (car act1) (car act2)))
               (not (equal (second act1) (second act2)))
               (act-seq-diff? (third act1) (third act2) stat-list)
           ) 
        ) 
        (4 (not (equal act1 act2)))
        ; reformatted 18.7.92
        (t (error "unknown action type"))
      )
  ) 
)

(defun calc-aqui-subst (subst)
  (dolist (ai subst)
    (dolist (aj subst)
      (when (equal (cdr aj) (car ai))
        (setf (cdr aj) (cdr ai))
      ) 
    ) 
  )
  (delete-if #'(lambda (ai) (equal (car ai) (cdr ai)))
    (delete-duplicates subst :test #'equal)
  ) 
) 
; vorsicht destruktiv

(defun sort-action-list (actions)
  (dolist (ai actions)
    (when (= (length ai) 3)
      (setf (third ai) (ext-primitive-sort-action-list (third ai)))
    )
  )
  (primitive-sort-action-list actions)
)
; vorsicht destruktiv

(defun primitive-sort-action-list (actions)
  (sort actions #'(lambda (ai aj)
                    (let ((la (length ai)) (lb (length aj)))
                      (or (< la lb)
                          (and (= la lb)
                               (string< (a_gstring (car ai)) (a_gstring (car aj)))
                          )
                      )
                    )
                  ) 
  ) 
)
; vorsicht destruktiv

(defun ext-primitive-sort-action-list (actions)
  (sort actions #'(lambda (ai aj)
                    (let ((la (length ai)) (lb (length aj)))
                      (or (< la lb)
                          (and (= la lb)
                               (or (string< (a_gstring (car ai)) (a_gstring (car aj)))
                                   (and (string= (a_gstring (car ai)) (a_gstring (car aj)))
                                        (string< (a_gstring (second ai)) (a_gstring (second aj)))
                                   )
                               )
                          )
                      )
                    )
                  ) 
  ) 
)
; vorsicht destruktiv

(defun apply-state-subst-to-action-list (subst action-list)
  (dolist (ai action-list action-list)
    (apply-state-subst-to-action subst ai)
  ) 
)
; vorsicht destruktiv

(defun apply-state-subst-to-action (subst action)
  (case (length action)
    (2 (let ((hv (cdr (assoc (second action) subst :test #'equal))))
         (when hv (setf (second action) hv))
       )
    )
    (3 (apply-state-subst-to-action-list subst (third action)))
    (4)
    (t (error "unknown action-type")) 
  )
  action 
)
; vorsicht destruktiv

(defun reduce-state-list (state-list &optional (without-sort nil) (talk t))
 ;(print-state-list state-list);
 (when talk (format t "starting action-sort..."))
 (unless without-sort
   (dolist (ai state-list)
     (setf (cdr ai) (sort-action-list (cdr ai)))
   )
 )
 (when talk (format t "done.~%starting search for equivalent states..."))
 ;(print-state-list state-list);
 (clrhash *red-h-tab)
 (let ((tmp-list state-list) hv (subst nil) (count 0) (percent 0)
       (mod (round (/ (* (length state-list) (1- (length state-list))) 10)))
      )
  (loop
    (unless tmp-list (return))
    (setq hv (pop tmp-list))
    (dolist (ai tmp-list)
      (incf count)
      (unless (ess-diff (car hv) (car ai) state-list (cdr hv) (cdr ai))
        (push (if (and (integerp (car ai)) (zerop (car ai)))
                (cons (car hv) (car ai))
                (cons (car ai) (car hv))
              )
              subst
        )
        (format t "~%~a: ~a~%~a: ~a~%" (car hv)
          (cdr (assoc (car hv) state-list :test #'equal))
          (car ai) (cdr (assoc (car ai) state-list :test #'equal))
        ) 
      )
      (when (zerop (mod count mod)) (format t "~a%..." (incf percent 20)))
      ; (when (and (zerop (mod count 5000)) (y-or-n-p "Abbruch?")) (break))
      ; for test
    ) 
  )
  (when talk (format t "done.~%starting calculation of state substitution..."))
  (setq subst (calc-aqui-subst subst))
  (when talk (format t "done.~%removing unecessary states..."))
  (dolist (ai subst)
    (setq state-list (delete (car ai) state-list :test #'equal :key #'car))
  )
  (when talk (format t "done.~%applying state substitution..."))
  ;(print-state-list state-list);  
  (dolist (ai state-list)
    (setf (cdr ai) (apply-state-subst-to-action-list subst (cdr ai)))
  )
  (when talk (format t "done.~%"))
  ;(print-state-list state-list);
  state-list 
 )
)
; new version 24.7.92

(defun a_gstring (obj)
  (typecase obj
    (symbol (string obj))
    (number (write-to-string obj))
    (character (make-string 1 :initial-element obj)) 
    (string obj)
    ; (t (error "cannot convert ~a to string." obj)) 
    (t (write-to-string obj))
  ) 
)
; from nn-scan-calc.lisp
; slightely changed

(defun print-state-list (state-list)
  (dolist (ai state-list)
    (format t "~a: ~a~%" (car ai) (cdr ai))
  ) 
  (terpri)
)

(defun optimize-grammar-parse-tab (&optional (grammar *default-grammar))
  (let* ((le (length (get-parse-tab grammar)))
         (hv (reduce-state-list (vector-to-a-list (grammar-parse-tab grammar))))
        )
    (if (< (length hv) le)
      (prog1
 (setf (grammar-parse-tab grammar) (make-parse-tab (simple-state-rename hv)))
 (format t "~&Could reduce the number of states in your grammar-parse-tab from ~a to ~a!"
   le (length (grammar-parse-tab grammar))
 )
      )
      (grammar-parse-tab grammar)
    )
  )
)
; new 14. & 15.7.92
; new version 16.7.92

 
