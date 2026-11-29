#ifndef EXPR_HPP
#define EXPR_HPP

#include <memory>
#include <string>

class ExprNode {
public:

  ExprNode() = default;

  virtual double evaluate(double x) const = 0;
  virtual double derivative(double x) const = 0;
  virtual std::string toString() const = 0;

  virtual ~ExprNode() = default;
};

class Expr {
  std::shared_ptr<ExprNode> mNode;

  Expr(std::shared_ptr<ExprNode> ptr) : mNode{std::move(ptr)} {}

public:
  Expr(double value);


  double evaluate(double x) const { return mNode->evaluate(x); }
  double derivative(double x) const { return mNode->derivative(x); }
  std::string toString() const { return mNode->toString(); }

  static const Expr x;

  friend Expr operator+(Expr lhs, Expr rhs);
  friend Expr operator-(Expr lhs, Expr rhs);
  friend Expr operator*(Expr lhs, Expr rhs);
  friend Expr operator/(Expr lhs, Expr rhs);
  friend Expr operator+(Expr operand);
  friend Expr operator-(Expr operand);
};


class Variable : public ExprNode {
public:
  double evaluate(double x) const override { return x; }
  double derivative(double x) const override { return 1.0; }
  std::string toString() const override { return "x"; }
};

const Expr Expr::x{std::make_shared<Variable>()};


class Constant : public ExprNode {
  double mValue;

public:
  explicit Constant(double value) : mValue{value} {}

  double evaluate(double x) const override { return mValue; }
  double derivative(double x) const override { return 0.0; }
  std::string toString() const override { return std::to_string(mValue); }
};

Expr::Expr(double value) : mNode{std::make_shared<Constant>(value)} {}


enum class UnaryOpKind {
  UOK_Plus, UOK_Minus
};

class UnaryOperator : public ExprNode {
  UnaryOpKind mOpKind;
  Expr mOperand;

public:
  UnaryOperator(UnaryOpKind op, Expr operand) : mOpKind{op}, mOperand{std::move(operand)} {}

  double evaluate(double x) const override {
    if (mOpKind == UnaryOpKind::UOK_Plus) return mOperand.evaluate(x);
    else return -mOperand.evaluate(x);
  }

  double derivative(double x) const override {
    if (mOpKind == UnaryOpKind::UOK_Plus) return mOperand.derivative(x);
    else return -mOperand.derivative(x);
  }

  std::string toString() const override {
    if (mOpKind == UnaryOpKind::UOK_Plus) return "+" + mOperand.toString();
    else return "-" + mOperand.toString();
  }
};


class BinaryOperator : public ExprNode {
protected:
  Expr mLeft;
  Expr mRight;

public:
  BinaryOperator(Expr left, Expr right)
      : mLeft{std::move(left)}, mRight{std::move(right)} {}
};


class PlusOp : public BinaryOperator {
public:
  using BinaryOperator::BinaryOperator;

  double evaluate(double x) const override {
    return mLeft.evaluate(x) + mRight.evaluate(x);
  }

  double derivative(double x) const override {
    return mLeft.derivative(x) + mRight.derivative(x);
  }

  std::string toString() const override {
    return "(" + mLeft.toString() + " + " + mRight.toString() + ")";
  }
};


class MinusOp : public BinaryOperator {
public:
  using BinaryOperator::BinaryOperator;

  double evaluate(double x) const override {
    return mLeft.evaluate(x) - mRight.evaluate(x);
  }

  double derivative(double x) const override {
    return mLeft.derivative(x) - mRight.derivative(x);
  }

  std::string toString() const override {
    return "(" + mLeft.toString() + " - " + mRight.toString() + ")";
  }
};


class MultiplyOp : public BinaryOperator {
public:
  using BinaryOperator::BinaryOperator;

  double evaluate(double x) const override {
    return mLeft.evaluate(x) * mRight.evaluate(x);
  }

  double derivative(double x) const override {
    return mLeft.derivative(x) * mRight.evaluate(x) + mLeft.evaluate(x) * mRight.derivative(x);
  }

  std::string toString() const override {
    return "(" + mLeft.toString() + " * " + mRight.toString() + ")";
  }
};


class DivideOp : public BinaryOperator {
public:
  using BinaryOperator::BinaryOperator;

  double evaluate(double x) const override {
    return mLeft.evaluate(x) / mRight.evaluate(x);
  }

  double derivative(double x) const override {
    double lv = mLeft.evaluate(x);
    double rv = mRight.evaluate(x);
    double ld = mLeft.derivative(x);
    double rd = mRight.derivative(x);
    return (ld * rv - lv * rd) / (rv * rv);
  }

  std::string toString() const override {
    return "(" + mLeft.toString() + " / " + mRight.toString() + ")";
  }
};


inline Expr operator+(Expr lhs, Expr rhs) {
  return Expr(std::make_shared<PlusOp>(std::move(lhs), std::move(rhs)));
}

inline Expr operator-(Expr lhs, Expr rhs) {
  return Expr(std::make_shared<MinusOp>(std::move(lhs), std::move(rhs)));
}

inline Expr operator*(Expr lhs, Expr rhs) {
  return Expr(std::make_shared<MultiplyOp>(std::move(lhs), std::move(rhs)));
}

inline Expr operator/(Expr lhs, Expr rhs) {
  return Expr(std::make_shared<DivideOp>(std::move(lhs), std::move(rhs)));
}

inline Expr operator+(Expr operand) {
  return Expr(std::make_shared<UnaryOperator>(UnaryOpKind::UOK_Plus, std::move(operand)));
}

inline Expr operator-(Expr operand) {
  return Expr(std::make_shared<UnaryOperator>(UnaryOpKind::UOK_Minus, std::move(operand)));
}

#endif // EXPR_HPP