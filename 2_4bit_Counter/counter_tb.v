// Counter Testbench - Yuvraj Singh Sikarwar
module counter_tb;
    reg clk, reset;
    wire [3:0] count;
    counter uut (.clk(clk),.reset(reset),.count(count));
    always #5 clk = ~clk;
    initial begin
        clk=0; reset=1; #10;
        reset=0;
        #160;
        $display("Counter test complete!");
        $finish;
    end
    initial begin
        $monitor("Time=%0t reset=%b count=%0d", $time, reset, count);
    end
endmodule
