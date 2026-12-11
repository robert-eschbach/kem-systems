(in-package 'scanner-generator)

(require "nn-scanner-generator")

(provide "nn-extra-patch")

(export '(make-opt-scan-net))

(defun make-opt-scan-net (expr &key trace-mode talk return sort pure-symbolic-nodes
                               &aux sort-list)
  "liefert fuer den regulaeren Ausdruck expr einen optimalen endl. Automaten"
  (when sort 
    (when talk (format t "calculating sorted lex-terms list..."))
    (setq sort-list (calc-sort-list expr))  
    (when talk (format t "done~%"))   
  )
  (block nil
    (when talk (format t "calculating NEA..."))
    (top-calc-nea expr) 
    (when talk (format t "done~%"))   
    (when trace-mode (format t "~%NEA:~%~%") (toplpr *node-set))
    (when (eq return :nea) (return))
    (when talk (format t "removing empty transitions..."))
    (remove-epss *node-set) 
    (when talk (format t "done~%"))   
    (when trace-mode (format t "~%new node set:~%~%") (toplpr *node-set))
    (when (eq return :epss-nea) (return))
    (when talk (format t "calculating DEA..."))
    (setq *node-set (calc-dea *node-set))
    (rename-scan-states *node-set)  
    (when talk (format t "done~%"))   
    (when trace-mode (format t "~%DEA:~%~%")  (toplpr *node-set))
    (when (eq return :dea) (return))
    (when talk (format t "calculating optimized DEA..."))
    (setq *node-set (opt-dea *node-set))
    (rename-scan-states *node-set)   
    (when talk (format t "done~%"))    
    (when trace-mode (format t "~%Optimized DEA:~%~%") (toplpr *node-set))
  )
  (if (or sort pure-symbolic-nodes)
    (term-sorted-node-list *node-set sort sort-list pure-symbolic-nodes) 
    *node-set
  )
)

(defun term-sorted-node-list (node-list sort sort-list pure-symbolic-nodes &aux hv)
  (dolist (ai node-list node-list)
    (setq hv 
      (prepare-a-state-term (scan-node-terms ai)
        :sort sort :sort-list sort-list :pure-symbolic-nodes pure-symbolic-nodes
      )
    )
    (setf (scan-node-terms ai) (if (listp hv) hv (list hv)))
  )
)
