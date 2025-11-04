/* Copyright (c) 2003-2025. The SimGrid Team. All rights reserved.          */

/* This program is free software; you can redistribute it and/or modify it
 * under the terms of the license (GNU LGPL) which comes with this package. */

#include "simgrid/s4u.hpp"

XBT_LOG_NEW_DEFAULT_CATEGORY(dag_tuto, "Messages specific for this s4u tutorial");

int main(int argc, char* argv[])
{

  simgrid::s4u::Engine e(&argc, argv);
  e.load_platform(argv[1]);

  simgrid::s4u::Host* tremblay = e.host_by_name("Tremblay");
  simgrid::s4u::Host* jupiter  = e.host_by_name("Jupiter");
  simgrid::s4u::Host* boivin  = e.host_by_name("Boivin");

  simgrid::s4u::ExecPtr get_iot_data_a = simgrid::s4u::Exec::init();
  simgrid::s4u::ExecPtr send_iot_data_a = simgrid::s4u::Exec::init();
  simgrid::s4u::ExecPtr exec_a = simgrid::s4u::Exec::init();

  simgrid::s4u::ExecPtr get_iot_data_b = simgrid::s4u::Exec::init();
  simgrid::s4u::ExecPtr send_iot_data_b = simgrid::s4u::Exec::init();
  simgrid::s4u::ExecPtr exec_b = simgrid::s4u::Exec::init();    

  simgrid::s4u::ExecPtr get_iot_data_c = simgrid::s4u::Exec::init();
  simgrid::s4u::ExecPtr send_iot_data_c = simgrid::s4u::Exec::init();
  simgrid::s4u::ExecPtr exec_c = simgrid::s4u::Exec::init();    


  simgrid::s4u::CommPtr c_get_iot_data_a = simgrid::s4u::Comm::sendto_init();
  simgrid::s4u::CommPtr c_send_iot_data_a = simgrid::s4u::Comm::sendto_init();
  simgrid::s4u::CommPtr c_send_result_a = simgrid::s4u::Comm::sendto_init();
  
  simgrid::s4u::CommPtr c_get_iot_data_b = simgrid::s4u::Comm::sendto_init();
  simgrid::s4u::CommPtr c_send_iot_data_b = simgrid::s4u::Comm::sendto_init();
  simgrid::s4u::CommPtr c_send_result_b = simgrid::s4u::Comm::sendto_init();

  simgrid::s4u::CommPtr c_get_iot_data_c = simgrid::s4u::Comm::sendto_init();
  simgrid::s4u::CommPtr c_send_iot_data_c = simgrid::s4u::Comm::sendto_init();

  exec_a->set_flops_amount(1e9);
  exec_b->set_flops_amount(1e9);
  exec_c->set_flops_amount(1e9);

  get_iot_data_a->set_flops_amount(0);
  send_iot_data_a->set_flops_amount(0);
  get_iot_data_b->set_flops_amount(0);
  send_iot_data_b->set_flops_amount(0);
  get_iot_data_c->set_flops_amount(0);
  send_iot_data_c->set_flops_amount(0);

  c_get_iot_data_a->set_payload_size(5e8);  
  c_send_iot_data_a->set_payload_size(5e8);
  c_send_result_a->set_payload_size(5e8);
  
  c_get_iot_data_b->set_payload_size(5e8);
  c_send_iot_data_b->set_payload_size(5e8);
  c_send_result_b->set_payload_size(5e8);
  

  c_get_iot_data_c->set_payload_size(5e8);  
  c_send_iot_data_c->set_payload_size(5e8);


  exec_a->set_name("exec_a");
  get_iot_data_a->set_name("get_iot_data_a");
  send_iot_data_a->set_name("send_iot_data_a");

  get_iot_data_b->set_name("get_iot_data_b");    
  send_iot_data_b->set_name("send_iot_data_b");          
  exec_b->set_name("exec_b");


  exec_c->set_name("exec_c");
  get_iot_data_c->set_name("get_iot_data_c");
  send_iot_data_c->set_name("send_iot_data_c");

  c_get_iot_data_a->set_name("c_get_iot_data_a");
  c_send_iot_data_a->set_name("c_send_iot_data_a");
  c_send_result_a->set_name("c_send_result_a");
  
  c_get_iot_data_b->set_name("c_get_iot_data_b");
  c_send_iot_data_b->set_name("c_send_iot_data_b");
  c_send_result_b->set_name("c_send_result_b");

  c_get_iot_data_c->set_name("c_get_iot_data_c");
  c_send_iot_data_c->set_name("c_send_iot_data_c");

  get_iot_data_a->add_successor(c_get_iot_data_a);     
  c_get_iot_data_a->add_successor(send_iot_data_a);
  send_iot_data_a->add_successor(c_send_iot_data_a);
  c_send_iot_data_a->add_successor(exec_a);      
  exec_a->add_successor(c_send_result_a);
  c_send_result_a->add_successor(get_iot_data_c);

  get_iot_data_b->add_successor(c_get_iot_data_b);     
  c_get_iot_data_b->add_successor(send_iot_data_b);
  send_iot_data_b->add_successor(c_send_iot_data_b);
  c_send_iot_data_b->add_successor(exec_b);      
  exec_b->add_successor(c_send_result_b);
  c_send_result_b->add_successor(get_iot_data_c);



  get_iot_data_c->add_successor(c_get_iot_data_c);
  c_get_iot_data_c->add_successor(send_iot_data_c);
  send_iot_data_c->add_successor(c_send_iot_data_c);
  c_send_iot_data_c->add_successor(exec_c);

  exec_a->set_host(tremblay);
  get_iot_data_a->set_host(tremblay);
  send_iot_data_a->set_host(tremblay);
  
  get_iot_data_b->set_host(jupiter);
  send_iot_data_b->set_host(jupiter);
  exec_b->set_host(jupiter);


  get_iot_data_c->set_host(boivin);
  send_iot_data_c->set_host(boivin);
  exec_c->set_host(boivin);


  c_get_iot_data_a->set_source(tremblay);
  c_get_iot_data_a->set_destination(tremblay);
  
  c_send_iot_data_a->set_source(tremblay);
  c_send_iot_data_a->set_destination(tremblay);

  c_send_result_a->set_source(tremblay);
  c_send_result_a->set_destination(boivin);

  c_get_iot_data_b->set_source(jupiter);
  c_get_iot_data_b->set_destination(jupiter);
  
  c_send_iot_data_b->set_source(jupiter);
  c_send_iot_data_b->set_destination(jupiter);
  
  c_send_result_b->set_source(boivin);
  c_send_result_b->set_destination(boivin);

  c_get_iot_data_c->set_source(boivin);
  c_get_iot_data_c->set_destination(boivin);  
  c_send_iot_data_c->set_source(boivin);
  c_send_iot_data_c->set_destination(boivin);
  

/*  
  c1->set_name("c1");
  c2->set_name("c2");
  c3->set_name("c3");
  t1->set_name("t1");

  c1->set_flops_amount(1e9);
  c2->set_flops_amount(5e9);
  c3->set_flops_amount(2e9);
  t1->set_payload_size(5e8);

  c1->add_successor(t1);
  t1->add_successor(c3);
  c2->add_successor(c3);

  c1->set_host(tremblay);
  c2->set_host(jupiter);
  c3->set_host(jupiter);
  t1->set_source(tremblay);
  t1->set_destination(jupiter);

  c1->start();
  c2->start();
*/
  //get_iot_data_a->start();
  get_iot_data_b->start();
  simgrid::s4u::Exec::on_completion_cb([](simgrid::s4u::Exec const& exec) {
    XBT_INFO("Exec '%s' is complete (start time: %f, finish time: %f)", exec.get_cname(),
             exec.get_start_time(), exec.get_finish_time());

    for (auto sucessor : exec.get_successors())
    {
      XBT_INFO("exec sucessor name '%s' ", sucessor->get_cname());
    }
  });

  simgrid::s4u::Comm::on_completion_cb([](simgrid::s4u::Comm const& comm) {
    XBT_INFO("Comm '%s' is complete (start time: %f, finish time: %f, src: %s , dest: %s)", comm.get_cname(),
             comm.get_start_time(), comm.get_finish_time(),comm.get_source()->get_cname(),comm.get_destination()->get_cname());
    for (auto sucessor : comm.get_successors())
    {
      XBT_INFO("comm sucessor name '%s' ", sucessor->get_cname());
    }

  });

  e.run();
  return 0;
}
