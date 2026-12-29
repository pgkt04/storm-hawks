"""Metadata-only player wrapper. The registered entry is after its lower body.

The independently reviewed image-relative words refer to other, still-held
labels. The caller, exception and registration permissions do not change.
"""
from listing.backward import registered
from listing.owner_overlay import Overlay, RUNS


PROFILE = Overlay('player', RUNS / 'sho-backward-methods-913311e/export',
                  'fba59732862d3031a26971d836b84007f9c4244b866570c7be7ac5946fcd8954',
                  '54b762287f39d5e2af379c269c3741a16f90739c2958fec1c1ac2ffa5c0f0c55')
ROOT = RUNS / 'sho-player-method-913311e'
PROPOSAL = '0fcb09d9e4391f1089fb7ca1eb1fc44c3bc9010a53339459607cb3b8d816cfd4'
PREFLIGHT = '47fa3dd874f81684806f99b7ccfee50531c8c5796df62dcbf3d8b5c6bc87a77d'


def qualify(program, raw, known):
    return registered(program, raw, known, PROFILE, ROOT, PROPOSAL, PREFLIGHT)
