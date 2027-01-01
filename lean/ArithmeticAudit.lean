import Lean
set_option maxRecDepth 20000
set_option maxHeartbeats 0
def intervals (n : Nat) : List Nat := List.range n
def distTriples : List (Nat × Nat × Nat) :=
 (intervals 22).flatMap fun a => (intervals 22).flatMap fun b =>
 (intervals 22).filterMap fun c => if a+b+c == 38 then some (a,b,c) else none
def cost (L : Nat) (xs : List Nat) (d : Nat) : Nat :=
 if d < 12 then 0 else if d < 16 then xs[d-12]! else L
def mcap (caps : List Nat) (d : Nat) : Nat :=
 min 16 (min ((21-d)*(20-d)/2) (if 12 ≤ d && d ≤ 16 then caps[d-12]! else 16))
def ravi (L R bonus : Int) (caps costs : List Nat) : Bool :=
 distTriples.all (fun ⟨a,b,c⟩ => decide (L ≤ Int.ofNat (cost L.toNat costs a + cost L.toNat costs b + cost L.toNat costs c))) &&
 (intervals 22).all (fun d => (intervals (mcap caps d + 1)).all (fun m =>
   let g : Int := 21 - 2 * Int.ofNat d
   let parity : Int := if d % 2 == 0 then 1 else -1
   decide (16 * Int.ofNat m * Int.ofNat (cost L.toNat costs d) + (if d == 19 then bonus*L else 0) ≤
   L*(g*g-1)+(2*L-4*R)*(g-parity))))
theorem generalPass : ravi 12 8 282 [4,4,5,6,8] [2,5,8,10] = true := by decide
theorem cleanPass : ravi 12 6 0 [3,3,4,6,7] [2,5,8,10] = true := by decide
theorem balancedPass : ravi 9 3 0 [3,3,3,5,6] [1,4,7,8] = true := by decide
theorem oneShortPass : ravi 7 3 0 [3,3,4,5,7] [1,3,5,6] = true := by decide
-- Integer-scaled rational endpoint differences. Multiply (7) by 648*48.
def terminalNumerator (u H : Int) : Int :=
 let K := 720 - 24*u*(21-u)
 648*48*2916*(u-17)*u -
 17*(35*(48*u*(42192+9*(K-H)) - 648*48*(16*u+2*u*u)) + 648*392*H + 648*48*4*u*(u-1))
theorem final20a : terminalNumerator 20 0 > 0 := by decide
theorem final20b : terminalNumerator 20 240 > 0 := by decide
theorem final21a : terminalNumerator 21 0 > 0 := by decide
theorem final21b : terminalNumerator 21 720 > 0 := by decide
#print axioms generalPass
#print axioms cleanPass
#print axioms balancedPass
#print axioms oneShortPass
#print axioms final20a
#print axioms final20b
#print axioms final21a
#print axioms final21b
