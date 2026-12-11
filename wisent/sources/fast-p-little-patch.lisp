(in-package 'fast-parser)

(defun get-st+ac (state st+ac-list) 
  "st+ac von state state aus st+ac-list"
  (if (numberp state)
    (assoc state st+ac-list) 
    (cons state
      (reduce #'append 
        (mapcar #'(lambda (ai) (get-st+ac1 ai st+ac-list))
                state
        )
      )
    )
  )
)
; new version 21.8.92

(defun get-st+ac1 (state st+ac-list) 
  "st+ac von state state aus st+ac-list"
  (if (numberp state)
    (cdr (assoc state st+ac-list)) 
    (reduce #'append 
      (mapcar #'(lambda (ai) (get-st+ac1 ai st+ac-list))
              state
      )
    )
  )
)
; new 21.8.92

(defun calc-compact-st+ac (st+ac &aux ue-tab hv-tab hv) 
  "Aufloesen von Nichtdeterminismen in st+ac"
  (dolist (aj (cdr st+ac) (cons (car st+ac) (append hv-tab ue-tab)))
    (if (= (length aj) 2)
      (if (setq hv (assoc (first aj) ue-tab))
        (if (numberp (second hv)) 
          (unless (= (second aj) (second hv))
            (setf (second hv) (sort (list (second aj) (second hv)) #'<=))
          )
          (unless (member (second aj) (second hv) :test #'=) 
            (setf (second hv) (sort (cons (second aj) (second hv)) #'<=)) 
          )
        ) 
        (push (copy-list aj) ue-tab)  
      ) 
      (push aj hv-tab)
    ) 
  )
)
; new version 21.8.92 (aber nur leicht modifiziert)  
; korrigiert 3.4.1991

(defun calc-determin-st+ac-list (st+ac-list)  
  "berechnen der deterministischen st+ac-list ausgehend von state 0"
  (let ((act-state 0) state-stack act-st+ac action-tab 
        (states-bisher-tab (make-hash-table :test #'equal))
        (erg-tab (make-hash-table :test #'equal))
       ); inserted 21.8.92
   (setf (gethash 0 states-bisher-tab) t)
   (loop  
    (push (setq act-st+ac (calc-compact-st+ac (get-st+ac act-state st+ac-list)))
          action-tab
    )
    (dolist (ai (states-in act-st+ac erg-tab))
                                     ; inserted 21.8.92
      (unless (gethash ai states-bisher-tab)
        (setf (gethash ai states-bisher-tab) t)
        (push ai state-stack)
      )
    ) 
    (unless state-stack (return (nreverse action-tab)))
    (setq act-state (pop state-stack))
   )
  ) 
)
; new version 30.7.92
; moved here from fast-p-patch replacing A21.8.92

(defun states-in (st+ac &optional (erg-tab (make-hash-table :test #'equal))
                        &aux erg
                 )
  "alle Zustaende in st+ac"
  (clrhash erg-tab)
  (dolist (ai (cdr st+ac))
    (if (= (length ai) 2)
      (unless (gethash (second ai) erg-tab)
        (setf (gethash (second ai) erg-tab) t)
      )
    ) 
  )
  (maphash #'(lambda (key val) (declare (ignore val)) (push key erg)) erg-tab)
  erg 
)
; new version 21.8.92
; new version 30.7.92
; moved here from fast-p-patch replacing A21.8.92
