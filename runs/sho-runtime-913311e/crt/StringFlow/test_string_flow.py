"""Synthetic listing metadata only. No binary, runtime, or W6 input."""
import sys
import unittest
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parent))
from string_flow import argument_window, trace

EBX = ['register',12,4]
ESP = ['register',16,4]
TMP = ['unique',64,4]
LOAD = (1,'MOV',[['COPY',EBX,[['ram',128,4]]]])
CALL = (1,'CALL',[['COPY',TMP,[EBX]],['CALLIND',None,[TMP]]])
RET = (1,'RET',[['RETURN',None,[['register',644,4]]]])
KILL = (1,'MOV',[['COPY',['register',13,1],[['const',0,1]]]])


def branch(n):
    return (1,'JZ',[['CBRANCH',None,[['ram',n,4],['register',518,1]]]])


def push(src):
    return (1,'PUSH',[['COPY',TMP,[src]],['INT_SUB',ESP,[ESP,['const',4,4]]],
                      ['STORE',None,[['space','ram',0],ESP,TMP]]])


class MetadataControls(unittest.TestCase):
    def test_partial_clobber_and_join(self):
        rows = dict(enumerate([LOAD,branch(3),KILL,CALL,RET]))
        self.assertEqual(trace(rows,0,0,True)['uses'], [{'pc':'0x3','unique_definition':False}])
        self.assertEqual(trace(dict(enumerate([LOAD,KILL,CALL,RET])),0,0,True)['uses'], [])

    def test_loop_and_calls(self):
        rows = dict(enumerate([LOAD,CALL,CALL,branch(1),RET]))
        self.assertEqual(trace(rows,0,0)['uses'], [{'pc':'0x1','unique_definition':False}])
        self.assertEqual(trace(rows,0,0,True)['uses'], [{'pc':'0x1','unique_definition':True},
                                                       {'pc':'0x2','unique_definition':True}])

    def test_unclassified_and_escape(self):
        for op in (branch(20), (1,'JMP',[['BRANCHIND',None,[EBX]]]), push(EBX),
                   (1,'CALL',[['COPY',TMP,[EBX]],['COPY',TMP,[['register',8,4]]],['CALLIND',None,[TMP]]])):
            with self.subTest(op=op), self.assertRaises(ValueError):
                trace(dict(enumerate([LOAD,op,RET])),0,0)

    def test_args(self):
        args = [push(['const',47,4]),push(['register',20,4])]
        rows = dict(enumerate([*args,CALL,RET]))
        self.assertEqual([a['source'] for a in argument_window(rows,2)], [['register',20,4],['const',47,4]])
        aliases = (1,'MOV',[['INT_ADD',['unique',8,4],[['const',4,4],ESP]],['COPY',TMP,[EBX]],
                            ['STORE',None,[['space','ram',0],['unique',8,4],TMP]]])
        for seq in ([*args,aliases,CALL,RET],[branch(2),*args,CALL,RET],[*args,CALL,CALL,RET]):
            with self.subTest(seq=seq), self.assertRaises(ValueError):
                argument_window(dict(enumerate(seq)),3)


if __name__ == '__main__':
    unittest.main()
