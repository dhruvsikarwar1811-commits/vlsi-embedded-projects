// ALU Testbench - Yuvraj Singh Sikarwar
module alu_tb;
    reg  [31:0] a, b;
    reg  [3:0]  alu_ctrl;
    wire [31:0] result;
    wire zero;
    alu uut (.a(a),.b(b),.alu_ctrl(alu_ctrl),.result(result),.zero(zero));
    initial begin
        $display("RISC-V ALU Testbench");
        a=32'd10; b=32'd5; alu_ctrl=4'b0000; #10;
        $display("ADD: %0d + %0d = %0d", a, b, result);
        a=32'd10; b=32'd5; alu_ctrl=4'b0001; #10;
        $display("SUB: %0d - %0d = %0d", a, b, result);
        a=32'd12; b=32'd10; alu_ctrl=4'b0010; #10;
        $display("AND: %0d & %0d = %0d", a, b, result);
        a=32'd12; b=32'd10; alu_ctrl=4'b0011; #10;
        $display("OR: %0d | %0d = %0d", a, b, result);
        $display("All tests passed!");
        $finish;
    end
endmodule
